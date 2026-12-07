// Optional client import. Existing files are backed up before any replacement.
#pragma once
namespace client_sync {
struct Status { int pvf=0,keys=0; bool reentry_fix=false; };
inline constexpr char original_big5[]="c3dde22a8b19e5deff5c498533e0830d13fec5605e81adeda9373841e6e22dec";
inline constexpr char fixed_big5[]="4827c2df105878c0c34982ab01f26a7352de741fc48a6df6bf814846ae0c2b63";
inline std::wstring selected(const std::wstring &instance) {return setting(instance+L"\\services.ini",L"client",L"directory");}
inline std::wstring private_path(const std::wstring &client) {
    return present(client+L"\\private_key.pem")?client+L"\\private_key.pem":client+L"\\privatekey.pem";
}
inline std::string client_private(const std::wstring &client) {
    auto path=private_path(client);
    return present(path)?read_file(path):default_game_private_key();
}
inline Status inspect(const std::wstring &instance,const std::vector<Service> &services) {
    Status result;auto client=selected(instance);if(client.empty()) return result;
    result.pvf=result.keys=3;
    try {
        auto path=client+L"\\Script.pvf";
        auto hash=file_sha256(path);
        DWORD attributes=GetFileAttributesW(path.c_str());
        result.reentry_fix=hash==original_big5 && attributes!=INVALID_FILE_ATTRIBUTES &&
            !(attributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT));
        result.pvf=hash==file_sha256(market::game_pvf(services))?1:2;
    }catch(...) {}
    try {
        auto pub=key_der(game_public_key(read_file(private_path(client))));
        auto game=game_directory(instance);
        result.keys=pub==key_der(read_file(game+L"\\publickey.pem")) &&
            pub==key_der(game_public_key(read_file(game+L"\\privatekey.pem")))?1:2;
        for(auto name:{L"publickey.pem",L"public_key.pem"})
            if(present(client+L"\\"+name) && key_der(read_file(client+L"\\"+name))!=pub) result.keys=2;
    }catch(...) {}
    return result;
}
inline std::wstring signature(const std::wstring &instance,const std::vector<Service> &services) {
    auto client=selected(instance);if(client.empty()) return {};
    std::wstring result=client;
    auto game=game_directory(instance);
    for(auto path:{client+L"\\Script.pvf",market::game_pvf(services),client+L"\\private_key.pem",client+L"\\privatekey.pem",
                   client+L"\\publickey.pem",client+L"\\public_key.pem",game+L"\\publickey.pem",game+L"\\privatekey.pem"}) {
        WIN32_FILE_ATTRIBUTE_DATA a{};
        if(GetFileAttributesExW(path.c_str(),GetFileExInfoStandard,&a))
            result+=L"|"+std::to_wstring(a.dwFileAttributes)+L":"+std::to_wstring(a.nFileSizeHigh)+L":"+
                std::to_wstring(a.nFileSizeLow)+L":"+std::to_wstring(log_time(a.ftLastWriteTime));
        else result+=L"|missing";
    }
    return result;
}
inline std::wstring import(const std::wstring &instance,const std::vector<Service> &services,const std::wstring &client) {
    for(const auto &s:services) if(running(s)) throw std::runtime_error("Stop services before importing client files");
    auto source=client+L"\\Script.pvf",target=market::game_pvf(services);
    auto hash=file_sha256(source); // Reject missing/inaccessible input before writes.
    bool keep_fixed_pvf=hash==original_big5 && present(target) && file_sha256(target)==fixed_big5;
    auto secret=client_private(client),pub=game_public_key(secret),der=key_der(pub);
    for(auto name:{L"private_key.pem",L"privatekey.pem"})
        if(present(client+L"\\"+name) && key_der(game_public_key(read_file(client+L"\\"+name)))!=der)
            throw std::runtime_error("Client private keys conflict; files preserved");
    for(auto name:{L"publickey.pem",L"public_key.pem"})
        if(present(client+L"\\"+name) && key_der(read_file(client+L"\\"+name))!=der)
            throw std::runtime_error("Client public/private keys do not match; files preserved");
    auto backup=instance+L"\\.mysql\\client-sync-"+unique_name();directory(backup);
    struct Change {std::wstring path,old,next;bool existed=false,committed=false;};
    std::vector<Change> changes;
    auto stage=[&](const std::wstring &path,const std::string *bytes,bool pvf=false) {
        if((!pvf && present(path) && read_file(path)==*bytes) || (pvf && present(path) && file_sha256(path)==hash)) return;
        auto label=std::to_wstring(changes.size());Change c{path,backup+L"\\"+label+L".before",path+L".sync-"+unique_name()};
        c.existed=present(path);
        if(c.existed) {
            if(pvf) {require(CopyFileW(path.c_str(),c.old.c_str(),TRUE),"Back up instance PVF");if(file_sha256(c.old)!=file_sha256(path)) throw std::runtime_error("PVF backup verification failed");}
            else write_private(c.old,read_file(path));
        }
        changes.push_back(c);
        if(pvf) {require(CopyFileW(source.c_str(),c.next.c_str(),TRUE),"Stage client PVF");if(file_sha256(c.next)!=hash || file_sha256(source)!=hash) throw std::runtime_error("Client PVF changed during import");}
        else write_private(c.next,*bytes);
    };
    try {
        if(!keep_fixed_pvf) stage(target,nullptr,true);
        auto game=game_directory(instance);
        stage(game+L"\\privatekey.pem",&secret);stage(game+L"\\publickey.pem",&pub);
        if(!present(client+L"\\private_key.pem")) stage(client+L"\\private_key.pem",&secret);
        if(!present(client+L"\\publickey.pem")) stage(client+L"\\publickey.pem",&pub);
        // Keep the instance association in the same rollback set as the files.
        auto config=instance+L"\\services.ini",next=backup+L"\\services.ini";
        require(CopyFileW(config.c_str(),next.c_str(),TRUE),"Stage client association");
        require(WritePrivateProfileStringW(L"client",L"directory",client.c_str(),next.c_str()),"Save client directory");
        auto bytes=read_file(next);stage(config,&bytes);
        std::string manifest;
        for(const auto &c:changes)
            manifest+=utf8_path(c.path)+"\t"+(c.existed?utf8_path(c.old):"new file")+"\n";
        write_private(backup+L"\\files.private.txt",manifest);
        for(auto &c:changes) {
            require(MoveFileExW(c.next.c_str(),c.path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH),"Commit client synchronization");c.committed=true;
        }
        WritePrivateProfileStringW(nullptr,nullptr,nullptr,(instance+L"\\services.ini").c_str());
        auto result=inspect(instance,services);
        if((!keep_fixed_pvf && result.pvf!=1) || result.keys!=1)
            throw std::runtime_error("Client synchronization verification failed");
    }catch(...) {
        bool restored=true;
        for(auto c=changes.rbegin();c!=changes.rend();++c) {
            if(c->committed) {
                if(c->existed) restored=CopyFileW(c->old.c_str(),c->path.c_str(),FALSE)!=FALSE && restored;
                else restored=DeleteFileW(c->path.c_str())!=FALSE && restored;
            }
            if(present(c->next)) DeleteFileW(c->next.c_str());
        }
        WritePrivateProfileStringW(nullptr,nullptr,nullptr,(instance+L"\\services.ini").c_str());
        if(!restored) throw std::runtime_error("Client import rollback incomplete; preserve client-sync backup and inspect file permissions");
        throw;
    }
    return std::wstring(keep_fixed_pvf?L"客户端密钥已同步。实例已使用修复版 BIG5 PVF。":L"客户端 PVF 与密钥已同步。")+
        L"\r\n客户端："+client+L"\r\n备份："+backup;
}

// Work on the verified client input; the package contains only an empty PVF.
inline std::string guarded_big5(std::string bytes) {
    auto word=[&](const std::string &data,size_t at) {return market::word(data,at);};
    auto put=[](std::string &data,size_t at,uint32_t value) {
        if(at>data.size() || data.size()-at<4) throw std::runtime_error("PVF field exceeds file");
        std::memcpy(data.data()+at,&value,4);
    };
    size_t header=4ull+word(bytes,0),begin=header+16;
    uint32_t length=word(bytes,header+4),crc=word(bytes,header+8),count=word(bytes,header+12);
    if(begin>bytes.size() || length>bytes.size()-begin) throw std::runtime_error("PVF directory is truncated");
    auto tree=market::Pvf::crypt(bytes.substr(begin,length),crc);
    if(mz_crc32(count,reinterpret_cast<const unsigned char *>(tree.data()),tree.size())!=crc)
        throw std::runtime_error("Invalid PVF tree checksum");
    size_t at=0;
    for(uint32_t index=0;index<count;++index) {
        uint32_t seed=word(tree,at),n=word(tree,at+4);at+=8;
        if(at>tree.size() || n>tree.size()-at) throw std::runtime_error("PVF pathname exceeds directory");
        auto name=market::normalized(tree.substr(at,n));at+=n;
        uint32_t size=word(tree,at),checksum=word(tree,at+4),offset=word(tree,at+8);
        if(name!="sqr/blood/blood_common.nut") {at+=12;continue;}
        size_t start=begin+length+uint64_t(offset);
        if(start>bytes.size() || size>bytes.size()-start) throw std::runtime_error("PVF script exceeds file");
        auto script=market::Pvf::crypt(bytes.substr(start,size),checksum);
        if(mz_crc32(seed,reinterpret_cast<const unsigned char *>(script.data()),script.size())!=checksum)
            throw std::runtime_error("Invalid PVF script checksum");
        auto callback=script.find("function drawCustomUI_Swordman");
        auto call=callback==std::string::npos?callback:script.find("drawTrainingroomMainUi(obj );",callback);
        if(call==std::string::npos) throw std::runtime_error("Expected training UI callback is absent");
        script.insert(call,"if (\"drawTrainingroomMainUi\" in getroottable()) ");
        std::string updated;
        for(size_t pos=0;pos<script.size();) {
            auto end=script.find('\n',pos);bool newline=end!=std::string::npos;
            auto line=script.substr(pos,newline?end-pos:std::string::npos);
            auto blank=line;
            if(!blank.empty() && blank.back()=='\r') blank.pop_back();
            if(!newline || blank.find_first_not_of(" \t")!=std::string::npos) {updated+=line;if(newline) updated+='\n';}
            pos=newline?end+1:script.size();
        }
        if(updated.size()>size) throw std::runtime_error("Guarded PVF script exceeds original size");
        updated.resize(size,' ');
        auto next=mz_crc32(seed,reinterpret_cast<const unsigned char *>(updated.data()),updated.size());
        put(tree,at+4,static_cast<uint32_t>(next));
        auto tree_crc=mz_crc32(count,reinterpret_cast<const unsigned char *>(tree.data()),tree.size());
        put(bytes,header+8,static_cast<uint32_t>(tree_crc));
        bytes.replace(begin,length,market::Pvf::crypt(tree,static_cast<uint32_t>(tree_crc),true));
        bytes.replace(start,size,market::Pvf::crypt(updated,static_cast<uint32_t>(next),true));
        return bytes;
    }
    throw std::runtime_error("Blood display script is absent from PVF");
}

inline std::wstring fix_client_pvf(const std::wstring &instance) {
    auto client=selected(instance);
    if(client.empty()) throw std::runtime_error("Select a client first");
    auto path=client+L"\\Script.pvf";
    DWORD attributes=GetFileAttributesW(path.c_str());
    if(attributes==INVALID_FILE_ATTRIBUTES || (attributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT)) ||
       file_sha256(path)!=original_big5)
        throw std::runtime_error("Client PVF no longer matches the affected BIG5 revision");

    auto backup=path+L".before-"+unique_name();
    auto staged=path+L".fix-"+unique_name();
    try {
        write_private(staged,guarded_big5(read_file(path)));
        if(file_sha256(staged)!=fixed_big5) throw std::runtime_error("Generated repair differs from the verified BIG5 PVF");
        require(CopyFileW(path.c_str(),backup.c_str(),TRUE),"Back up client PVF");
        if(file_sha256(backup)!=original_big5 || file_sha256(path)!=original_big5)
            throw std::runtime_error("Client PVF changed while preparing the repair");
        require(MoveFileExW(staged.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH),
                "Replace client PVF. Close the game and check directory permissions");
    } catch(...) {
        DeleteFileW(staged.c_str());
        throw;
    }
    return L"已修复客户端 PVF。\r\n原文件备份："+backup;
}
}
