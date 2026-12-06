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

inline std::wstring fix_client_pvf(const std::wstring &instance,const std::wstring &assets) {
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
        ResourceZip(assets+L"\\native.zip").extract({{"home/neople/game/Script.pvf",staged}},false);
        if(file_sha256(staged)!=fixed_big5) throw std::runtime_error("The package does not contain the verified BIG5 PVF");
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
