#include "save_store.h"
#include <windows.h>
#include <bcrypt.h>
#include <strsafe.h>
#include <algorithm>
#include <array>
#include <cstring>
#include <utility>
#include <vector>

namespace ew {
namespace {
constexpr size_t SaveNameOffset = 0xA20;
constexpr size_t SaveNameBytes = 120;
constexpr size_t MaxStateBytes = 400 * 1024;

bool ReadSavePath(void* world, char (&path)[SaveNameBytes])
{
    if (!world) return false;
    __try { std::memcpy(path, static_cast<unsigned char*>(world) + SaveNameOffset, sizeof(path)); }
    __except(EXCEPTION_EXECUTE_HANDLER) { return false; }
    path[sizeof(path)-1]=0;
    return true;
}

const char* SaveSlotName(const char* path)
{
    if (std::strncmp(path,"save/",5)!=0 && std::strncmp(path,"save\\",5)!=0) return nullptr;
    const char* name=path+5;
    if (!*name || std::strcmp(name,".")==0 || std::strcmp(name,"..")==0) return nullptr;
    for (const char* character=name;*character;++character) {
        const unsigned char c=static_cast<unsigned char>(*character);
        const bool alpha=(c>='A'&&c<='Z')||(c>='a'&&c<='z');
        const bool digit=c>='0'&&c<='9';
        if (!(alpha || digit || c==' ' || c=='-' || c=='_' || c=='(' || c==')' || c=='.')) return nullptr;
    }
    return name;
}

bool Paths(const TsmHost* host, const char* name, char* dir, size_t dirSize, char* state, size_t stateSize, char* height, size_t heightSize)
{
    if (!host || !host->exeModule || !name) return false;
    char exe[MAX_PATH]{};
    const DWORD length=GetModuleFileNameA(static_cast<HMODULE>(host->exeModule),exe,static_cast<DWORD>(sizeof(exe)));
    if (!length || length>=sizeof(exe)) return false;
    char* slash=std::strrchr(exe,'\\');
    if (!slash) slash=std::strrchr(exe,'/');
    if (!slash) return false;
    *slash=0;
    if (FAILED(StringCchPrintfA(dir,dirSize,"%s\\media_soviet\\save\\%s",exe,name))) return false;
    if (FAILED(StringCchPrintfA(state,stateSize,"%s\\earthworks.dat",dir))) return false;
    if (FAILED(StringCchPrintfA(height,heightSize,"%s\\heightmap.dds",dir))) return false;
    return true;
}

bool HashFile(const char* path, std::array<uint8_t,32>* digest)
{
    if (!path || !digest) return false;
    HANDLE file=CreateFileA(path,GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
    if (file==INVALID_HANDLE_VALUE) return false;
    LARGE_INTEGER size{};
    if (!GetFileSizeEx(file,&size) || size.QuadPart<0 || size.QuadPart>256ll*1024*1024) { CloseHandle(file); return false; }
    BCRYPT_ALG_HANDLE alg=nullptr; BCRYPT_HASH_HANDLE hash=nullptr;
    DWORD objectBytes=0, got=0, hashBytes=0;
    bool ok=BCryptOpenAlgorithmProvider(&alg,BCRYPT_SHA256_ALGORITHM,nullptr,0)>=0
        && BCryptGetProperty(alg,BCRYPT_OBJECT_LENGTH,reinterpret_cast<PUCHAR>(&objectBytes),sizeof(objectBytes),&got,0)>=0
        && BCryptGetProperty(alg,BCRYPT_HASH_LENGTH,reinterpret_cast<PUCHAR>(&hashBytes),sizeof(hashBytes),&got,0)>=0
        && hashBytes==digest->size();
    std::vector<UCHAR> object(objectBytes);
    if (ok) ok=BCryptCreateHash(alg,&hash,object.data(),objectBytes,nullptr,0,0)>=0;
    std::array<UCHAR,64*1024> buffer{};
    while (ok) {
        DWORD read=0;
        if (!ReadFile(file,buffer.data(),static_cast<DWORD>(buffer.size()),&read,nullptr)) { ok=false; break; }
        if (!read) break;
        ok=BCryptHashData(hash,buffer.data(),read,0)>=0;
    }
    if (ok) ok=BCryptFinishHash(hash,digest->data(),static_cast<ULONG>(digest->size()),0)>=0;
    if (hash) BCryptDestroyHash(hash);
    if (alg) BCryptCloseAlgorithmProvider(alg,0);
    CloseHandle(file); return ok;
}

bool ReadStateBytes(HANDLE file, std::vector<uint8_t>* bytes)
{
    LARGE_INTEGER size{};
    if (!GetFileSizeEx(file,&size) || size.QuadPart<0 || size.QuadPart>static_cast<LONGLONG>(MaxStateBytes)) return false;
    bytes->resize(static_cast<size_t>(size.QuadPart));
    size_t offset=0; bool ok=true;
    while (offset<bytes->size()) {
        DWORD read=0; const DWORD ask=static_cast<DWORD>(std::min<size_t>(bytes->size()-offset,64*1024));
        if (!ReadFile(file,bytes->data()+offset,ask,&read,nullptr) || !read) { ok=false; break; }
        offset+=read;
    }
    return ok;
}

bool ReadStateFile(const char* path, std::vector<uint8_t>* bytes)
{
    HANDLE file=CreateFileA(path,GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
    if (file==INVALID_HANDLE_VALUE) return false;
    const bool ok=ReadStateBytes(file,bytes);
    CloseHandle(file);
    return ok;
}

bool WriteStateFile(const char* path, const std::vector<uint8_t>& bytes)
{
    char temp[MAX_PATH]{};
    if (FAILED(StringCchPrintfA(temp,sizeof(temp),"%s.tmp",path))) return false;
    HANDLE file=CreateFileA(temp,GENERIC_WRITE,0,nullptr,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);
    if (file==INVALID_HANDLE_VALUE) return false;
    size_t offset=0; bool ok=true;
    while (offset<bytes.size()) {
        DWORD wrote=0; const DWORD ask=static_cast<DWORD>(std::min<size_t>(bytes.size()-offset,64*1024));
        if (!WriteFile(file,bytes.data()+offset,ask,&wrote,nullptr) || !wrote) { ok=false; break; }
        offset+=wrote;
    }
    if (ok) ok=FlushFileBuffers(file)!=0;
    CloseHandle(file);
    if (!ok) { DeleteFileA(temp); return false; }
    if (!MoveFileExA(temp,path,MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)) { DeleteFileA(temp); return false; }
    return true;
}
}

StateSaveResult SaveDurableState(const TsmHost* host, void* world, const DurableState& source)
{
    char path[SaveNameBytes]{},dir[MAX_PATH]{},statePath[MAX_PATH]{},heightPath[MAX_PATH]{};
    if (!ReadSavePath(world,path)) return StateSaveResult::Failed;
    if (std::strcmp(path,"saved_last")==0) return StateSaveResult::SkippedExitSnapshot;
    if (!Paths(host,SaveSlotName(path),dir,sizeof(dir),statePath,sizeof(statePath),heightPath,sizeof(heightPath))) return StateSaveResult::Failed;
    DurableState snapshot=source;
    if (!HashFile(heightPath,&snapshot.terrainFingerprint)) return StateSaveResult::Failed;
    std::vector<uint8_t> bytes;
    if (!EncodeState(snapshot,&bytes) || bytes.size()>MaxStateBytes) return StateSaveResult::Failed;
    return WriteStateFile(statePath,bytes) ? StateSaveResult::Saved : StateSaveResult::Failed;
}

StateLoadResult LoadDurableState(const TsmHost* host, void* world, DurableState* state, MismatchedCompanion* mismatch)
{
    char path[SaveNameBytes]{},dir[MAX_PATH]{},statePath[MAX_PATH]{},heightPath[MAX_PATH]{};
    if (!ReadSavePath(world,path) || !Paths(host,SaveSlotName(path),dir,sizeof(dir),statePath,sizeof(statePath),heightPath,sizeof(heightPath))) return StateLoadResult::Unavailable;
    if (GetFileAttributesA(statePath)==INVALID_FILE_ATTRIBUTES) return GetLastError()==ERROR_FILE_NOT_FOUND ? StateLoadResult::Missing : StateLoadResult::Unavailable;
    std::vector<uint8_t> bytes; DurableState parsed; std::array<uint8_t,32> fingerprint{};
    if (!ReadStateFile(statePath,&bytes) || !DecodeState(bytes.data(),bytes.size(),&parsed)) return StateLoadResult::Corrupt;
    if (!HashFile(heightPath,&fingerprint)) return StateLoadResult::Unavailable;
    const bool matches=FingerprintMatches(parsed,fingerprint);
    *state=std::move(parsed);
    if (matches) return StateLoadResult::Loaded;
    *mismatch={statePath,std::move(bytes)};
    return StateLoadResult::TerrainMismatch;
}

bool DiscardMismatchedCompanion(const MismatchedCompanion& mismatch)
{
    // Compare and delete through the same handle to protect a replacement
    // companion that appeared while the dialog was open.
    HANDLE file=CreateFileA(mismatch.path.c_str(),GENERIC_READ|DELETE,FILE_SHARE_READ,
        nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
    if (file==INVALID_HANDLE_VALUE) {
        const DWORD error=GetLastError();
        return error==ERROR_FILE_NOT_FOUND||error==ERROR_PATH_NOT_FOUND;
    }
    std::vector<uint8_t> bytes;
    FILE_DISPOSITION_INFO disposition{TRUE};
    const bool removed=ReadStateBytes(file,&bytes)&&bytes==mismatch.bytes
        &&SetFileInformationByHandle(file,FileDispositionInfo,&disposition,sizeof(disposition))!=0;
    CloseHandle(file);
    return removed;
}

} // namespace ew
