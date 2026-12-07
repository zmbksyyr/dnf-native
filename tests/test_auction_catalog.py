"""Compare embedded auction categories with their verified PVF source."""
import argparse
import hashlib
import json
from pathlib import Path
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from bootstrap import external_output

PROBE = r'''
#include "CONTROLLER_SOURCE"
#include <cstdio>
int wmain(int argc,wchar_t **argv) {
    if(argc!=5) return 2;
    try {
        market::Pvf reference(ResourceZip(argv[2]).read("home/neople/game/Script.pvf"));
        if(market::category_reference(reference)!=market::packaged_categories()) return 4;
        auto c=market::catalog(argv[1]);
        auto dat=c.dat(); write_private(argv[3],dat);
        std::string excluded;
        for(const auto &v:c.items) if(!v.second.reason.empty()) excluded+=std::to_string(v.first)+"\t"+v.second.reason+"\n";
        write_private(argv[4],excluded);
        std::printf("%zu %u %u %u %u\n",c.items.size(),c.excluded,c.max_level,c.max_refine,c.encoding);
        bool invalid=false;
        try { market::Pvf::tokens("bad"); } catch(const std::exception &) { invalid=true; }
        if(!invalid || market::parse_dat(dat).size()!=c.items.size()-c.excluded) return 3;
        return 0;
    } catch(const std::exception &e) { std::fprintf(stderr,"%s\n",e.what()); return 1; }
}
'''

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--gui-build',type=Path,required=True)
    parser.add_argument('--reference-zip',type=Path,required=True)
    parser.add_argument('--pvf',type=Path,action='append',required=True)
    parser.add_argument('--output',type=Path,required=True)
    parser.add_argument('--expect-item',action='append',default=[],help='item ID:category, required in every emitted index')
    parser.add_argument('--expect-hash',action='append',default=[],help='PVF SHA256:index SHA256 for byte-exact regression')
    args=parser.parse_args()
    work=external_output(args.output);work.mkdir(parents=True,exist_ok=True)
    receipt=json.loads((args.gui_build/'build-receipt.json').read_text('utf-8'))
    probe=work/'catalog.cpp'
    probe.write_text(PROBE.replace('CONTROLLER_SOURCE',(ROOT/'src/controller/controller_gui.cpp').as_posix()),encoding='utf-8')
    command=receipt['command'][:]
    command.remove('-mwindows')
    command[command.index(str(ROOT/'src/controller/controller_gui.cpp'))]=str(probe)
    command[command.index('-o')+1]=str(work/'catalog.exe')
    subprocess.run(command,cwd=ROOT,check=True)
    rows=[]
    expected_hashes=dict(value.split(':',1) for value in args.expect_hash)
    for index,pvf in enumerate(args.pvf):
        before=hashlib.file_digest(pvf.open('rb'),'sha256').hexdigest()
        dest=work/('catalog-'+str(index)+'.dat');excluded=work/('excluded-'+str(index)+'.txt')
        r=subprocess.run([str(work/'catalog.exe'),str(pvf),str(args.reference_zip),str(dest),str(excluded)],capture_output=True,timeout=180)
        (work/('catalog-'+str(index)+'.stdout')).write_bytes(r.stdout)
        (work/('catalog-'+str(index)+'.stderr')).write_bytes(r.stderr)
        assert r.returncode==0,r.stderr.decode('utf-8','replace')
        total,omitted,level,refine,encoding=map(int,r.stdout.split())
        assert total>0 and total>omitted and before==hashlib.file_digest(pvf.open('rb'),'sha256').hexdigest()
        items={int(line.split(' ',1)[0]):int(line.rsplit(' ',1)[1]) for line in dest.read_text('utf-8').splitlines()}
        for expected in args.expect_item:
            iid,category=map(int,expected.split(':'))
            assert items.get(iid)==category,(pvf,iid)
        dat_hash=hashlib.sha256(dest.read_bytes()).hexdigest()
        if before in expected_hashes:assert dat_hash==expected_hashes[before],pvf
        row={'pvf':str(pvf),'pvf_sha256':before,'definitions':total,'indexed':total-omitted,'excluded':omitted,'level':level,'refine':refine,'encoding':encoding,'dat':str(dest),'dat_sha256':dat_hash,'expected_items':args.expect_item,'matched_known_hash':before in expected_hashes,'exit_code':r.returncode}
        rows.append(row);print(json.dumps(row),flush=True)
    (work/'receipt.json').write_text(json.dumps({'passed':True,'command':command,'rows':rows},indent=2),encoding='utf-8')

if __name__=='__main__':main()
