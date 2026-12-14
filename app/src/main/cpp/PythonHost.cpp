#include "common/Signatures.h"
#include "common/FunctionsAddress.h"
#include "scripts/ScriptRuntime.h"
#include "scripts/PythonScriptAbi.h"
#include "dobby.h"
#include <jni.h>
#include <link.h>
#include <android/log.h>
#include <unistd.h>
#include <fcntl.h>
#include <cerrno>
#include <cstring>
#include <mutex>
#include <atomic>
#include <chrono>

namespace script_host {
namespace {
std::mutex initMutex;
std::string status="等待游戏原生库";
void* original=nullptr;
bool installed=false;
std::atomic<bool> running{false};

void tick(void* actor){
    auto stock=reinterpret_cast<void(*)(void*)>(__atomic_load_n(&original,__ATOMIC_ACQUIRE));
    if(!stock)return;
    stock(actor);
    if(!running.load(std::memory_order_acquire)||!actor)return;
    const uintptr_t base=Base();
    uintptr_t client=0;
    if(!Read(uintptr_t(actor)+FunctionsAddress::Actor_clientFieldOffset,&client,sizeof(client))||!client)return;
    if(reinterpret_cast<void*(*)(void*)>(base+FunctionsAddress::Actor_client)(actor)!=reinterpret_cast<void*>(client))return;
    uintptr_t header=0;
    if(!Read(client,&header,sizeof(header)))return;
    auto* dimension=reinterpret_cast<void*(*)(void*)>(base+FunctionsAddress::Actor_dimension)(actor);
    if(!dimension)return;
    static thread_local uintptr_t lastActor=0,lastDimension=0;
    static thread_local auto last=std::chrono::steady_clock::now();
    auto now=std::chrono::steady_clock::now();
    if(lastActor && (lastActor!=uintptr_t(actor)||lastDimension!=uintptr_t(dimension)||now-last>std::chrono::seconds(2)))local_python::OnSessionBoundary();
    lastActor=uintptr_t(actor);
    lastDimension=uintptr_t(dimension);
    last=now;
    local_python::OnLocalPlayerTick(actor,uintptr_t(dimension));
}

int gather(dl_phdr_info* info,size_t,void* data){
    if(!info->dlpi_name||!std::strstr(info->dlpi_name,"libminecraftpe.so"))return 0;
    auto& image=*static_cast<Image*>(data);
    image.base=info->dlpi_addr;
    for(size_t i=0;i<info->dlpi_phnum;++i){
        const auto& p=info->dlpi_phdr[i];
        if(p.p_vaddr>UINTPTR_MAX-image.base||p.p_memsz>UINTPTR_MAX-image.base-p.p_vaddr)continue;
        uintptr_t start=image.base+p.p_vaddr;
        if(p.p_type==PT_LOAD && p.p_flags&PF_R){
            arm64_signature::CodeRange r{reinterpret_cast<const uint8_t*>(start),size_t(p.p_memsz),start};
            if(p.p_flags&PF_X){
                r.size=p.p_filesz;
                image.code.push_back(r);
            }else image.data.push_back(r);
            if(p.p_flags&PF_W)image.writable.push_back(r);
        }
        if(p.p_type==PT_NOTE){
            size_t cursor=0;
            while(cursor+12<=p.p_filesz){
                uint32_t note[3];
                if(!Read(start+cursor,note,12))break;
                cursor+=12;
                size_t n=(size_t(note[0])+3)&~size_t(3),d=(size_t(note[1])+3)&~size_t(3);
                if(n>p.p_filesz-cursor || d>p.p_filesz-cursor-n)break;
                char name[4]{};
                if(note[0]==4&&note[2]==3&&Read(start+cursor,name,4)&&!std::memcmp(name,"GNU",4)&&note[1]<=64){
                    image.buildId.resize(note[1]);
                    if(!Read(start+cursor+n,image.buildId.data(),image.buildId.size()))image.buildId.clear();
                }
                cursor+=n+d;
            }
        }
    }
    return 1;
}
}

bool Read(uintptr_t address,void* output,size_t size) noexcept{
    if(!address||!output||!size||size>4096||size>UINTPTR_MAX-address)return false;
    struct Channel{
        int fd[2]{-1,-1};
        ~Channel(){reset();}
        void reset(){for(int& f:fd){if(f>=0)close(f);f=-1;}}
    };
    static thread_local Channel channel;
    if(channel.fd[0]<0 && pipe2(channel.fd,O_CLOEXEC|O_NONBLOCK))return false;
    ssize_t written;
    do{written=write(channel.fd[1],reinterpret_cast<const void*>(address),size);}while(written<0&&errno==EINTR);
    if(written!=ssize_t(size)){channel.reset();return false;}
    ssize_t received;
    do{received=read(channel.fd[0],output,size);}while(received<0&&errno==EINTR);
    if(received!=ssize_t(size)){channel.reset();return false;}
    return true;
}

bool EnsureTickObserver(){
    std::lock_guard<std::mutex> lock(initMutex);
    if(installed)return running.load();
    Image image;
    dl_iterate_phdr(gather,&image);
    if(!image.base){
        status="等待 libminecraftpe.so 加载";
        return false;
    }
    if(!Resolve(image,&status))return false;
    local_python::abi::Targets api;
    if(!local_python::abi::Verify(image.base,&api,[&](uintptr_t off,uintptr_t* p){return CodeOffset(image.base,off,4,p);},[&](uintptr_t off,size_t,uintptr_t* p){*p=image.base+off;return FunctionsAddress::IsResolvedAddress(image.base,*p);},Read)){
        status="Python 对象／字节码 ABI 校验失败";
        return false;
    }
    const uintptr_t target=image.base+FunctionsAddress::Player_normalTick;
    int code=DobbyHook(reinterpret_cast<void*>(target),reinterpret_cast<void*>(tick),&original);
    installed=__atomic_load_n(&original,__ATOMIC_ACQUIRE)!=nullptr;
    running.store(code==0&&installed,std::memory_order_release);
    status=running?"已就绪：3.10.5 / Python 2.7":"Player tick Hook 安装失败";
    local_python::WriteLog(running?ANDROID_LOG_INFO:ANDROID_LOG_ERROR,
        running?"Python host initialized: reviewed 3.10.5 / Python 2.7":"Python host initialization failed: Player tick hook unavailable");
    return running;
}

std::string InitializationStatus(){
    std::lock_guard<std::mutex> lock(initMutex);
    return status;
}

bool Operational() noexcept{
    return running.load(std::memory_order_acquire);
}
}

static jboolean native_init(JNIEnv*,jclass){
    try{return script_host::EnsureTickObserver();}catch(...){return false;}
}

static jboolean native_ready(JNIEnv*,jclass){
    return script_host::Operational();
}

static jboolean native_start(JNIEnv* e,jclass,jbyteArray path){
    if(!path)return false;
    jsize n=e->GetArrayLength(path);
    if(n<1||n>4096)return false;
    std::string text(n,'\0');
    e->GetByteArrayRegion(path,0,n,reinterpret_cast<jbyte*>(text.data()));
    if(e->ExceptionCheck())return false;
    try{return local_python::SubmitPath(text);}catch(...){return false;}
}

static jbyteArray native_snapshot(JNIEnv* e,jclass){
    std::string text=local_python::StatusJson();
    if(!script_host::Operational()){
        text="{\"phase\":6,\"detail\":"+local_python::QuoteStatus(script_host::InitializationStatus())+"}";
    }
    jbyteArray b=e->NewByteArray(jsize(text.size()));
    if(b)e->SetByteArrayRegion(b,0,jsize(text.size()),reinterpret_cast<const jbyte*>(text.data()));
    return b;
}

static jboolean native_startup(JNIEnv*,jclass){
    try{return local_python::SubmitStartup();}catch(...){return false;}
}

static jboolean native_set_chunk_display(JNIEnv*,jclass,jboolean enabled,jint range){
    try{
        if(!script_host::Operational()){
            if(!script_host::EnsureTickObserver())return false;
        }
        int r=(int)range;
        if(r<1)r=1;
        if(r>5)r=5;
        std::string script=
            "import sys\n"
            "import mod.client.extraClientApi as clientApi\n"
            "ClientSystem = clientApi.GetClientSystemCls()\n"
            "class ChunkBorderSystem(ClientSystem):\n"
            "    def __init__(self, namespace, systemName):\n"
            "        super(ChunkBorderSystem, self).__init__(namespace, systemName)\n"
            "        self.enabled = False\n"
            "        self.render_distance = "+std::to_string(r)+"\n"
            "        self.rendered_lines = []\n"
            "        self.current_key = None\n"
            "        self.levelId = None\n"
            "        self.localPlayerId = None\n"
            "        self.update_timer = None\n"
            "        self.ListenForEvent(clientApi.GetEngineNamespace(), clientApi.GetEngineSystemName(), 'LeaveGameClientEvent', self, self.OnLeave)\n"
            "        self.ListenForEvent(clientApi.GetEngineNamespace(), clientApi.GetEngineSystemName(), 'LeaveGameFinishClientEvent', self, self.OnLeave)\n"
            "    def get_game_comp(self):\n"
            "        lvl = clientApi.GetLevelId()\n"
            "        if not lvl:\n"
            "            return None\n"
            "        try:\n"
            "            return clientApi.GetEngineCompFactory().CreateGame(lvl)\n"
            "        except Exception:\n"
            "            return None\n"
            "    def clear_lines(self):\n"
            "        lines = self.rendered_lines\n"
            "        self.rendered_lines = []\n"
            "        cur_lvl = clientApi.GetLevelId()\n"
            "        if not cur_lvl or cur_lvl != self.levelId:\n"
            "            return\n"
            "        for l in lines:\n"
            "            try:\n"
            "                if l is not None:\n"
            "                    l.Remove()\n"
            "            except Exception:\n"
            "                pass\n"
            "    def update(self):\n"
            "        if not self.enabled:\n"
            "            return\n"
            "        try:\n"
            "            cur_lvl = clientApi.GetLevelId()\n"
            "            cur_pid = clientApi.GetLocalPlayerId()\n"
            "            if not cur_lvl or not cur_pid:\n"
            "                return\n"
            "            if cur_lvl != self.levelId or cur_pid != self.localPlayerId:\n"
            "                self.rendered_lines = []\n"
            "                self.update_timer = None\n"
            "                self.current_key = None\n"
            "                self.levelId = cur_lvl\n"
            "                self.localPlayerId = cur_pid\n"
            "            pos_comp = clientApi.GetEngineCompFactory().CreatePos(self.localPlayerId)\n"
            "            if not pos_comp:\n"
            "                return\n"
            "            pos = pos_comp.GetPos()\n"
            "            if not pos:\n"
            "                return\n"
            "            px, py, pz = pos\n"
            "            bx = divmod(int(px), 16)[0]\n"
            "            bz = divmod(int(pz), 16)[0]\n"
            "            gy = int(py) - 1\n"
            "            key = (bx, bz, gy)\n"
            "            if key == self.current_key and self.rendered_lines:\n"
            "                return\n"
            "            self.current_key = key\n"
            "            self.clear_lines()\n"
            "            gyf = float(gy)\n"
            "            rd = self.render_distance\n"
            "            drawing_comp = clientApi.GetEngineCompFactory().CreateDrawing(self.levelId)\n"
            "            if not drawing_comp:\n"
            "                return\n"
            "            for cx in range(bx - rd, bx + rd + 2):\n"
            "                line = drawing_comp.AddLineShape((float(cx * 16), gyf, float(pz - rd * 16)), (float(cx * 16), gyf, float(pz + rd * 16)), (0.0, 0.0, 1.0))\n"
            "                if line:\n"
            "                    line.SetPriority(100)\n"
            "                    self.rendered_lines.append(line)\n"
            "            for cz in range(bz - rd, bz + rd + 2):\n"
            "                line = drawing_comp.AddLineShape((float(px - rd * 16), gyf, float(cz * 16)), (float(px + rd * 16), gyf, float(cz * 16)), (1.0, 0.0, 0.0))\n"
            "                if line:\n"
            "                    line.SetPriority(100)\n"
            "                    self.rendered_lines.append(line)\n"
            "        except Exception:\n"
            "            pass\n"
            "    def set_enabled(self, enabled):\n"
            "        self.enabled = bool(enabled)\n"
            "        cur_lvl = clientApi.GetLevelId()\n"
            "        cur_pid = clientApi.GetLocalPlayerId()\n"
            "        if not cur_lvl or not cur_pid:\n"
            "            self.rendered_lines = []\n"
            "            self.update_timer = None\n"
            "            self.current_key = None\n"
            "            self.levelId = None\n"
            "            self.localPlayerId = None\n"
            "            return\n"
            "        if cur_lvl != self.levelId or cur_pid != self.localPlayerId:\n"
            "            self.rendered_lines = []\n"
            "            self.update_timer = None\n"
            "            self.current_key = None\n"
            "            self.levelId = cur_lvl\n"
            "            self.localPlayerId = cur_pid\n"
            "        if self.enabled:\n"
            "            self.current_key = None\n"
            "            if self.update_timer is None:\n"
            "                gc = self.get_game_comp()\n"
            "                if gc:\n"
            "                    self.update_timer = gc.AddRepeatedTimer(0.5, self.update)\n"
            "            self.update()\n"
            "        else:\n"
            "            if self.update_timer is not None:\n"
            "                try:\n"
            "                    gc = self.get_game_comp()\n"
            "                    if gc:\n"
            "                        gc.CancelTimer(self.update_timer)\n"
            "                except Exception:\n"
            "                    pass\n"
            "                self.update_timer = None\n"
            "            self.clear_lines()\n"
            "            self.current_key = None\n"
            "    def set_range(self, val):\n"
            "        try:\n"
            "            new_val = int(val)\n"
            "            if 1 <= new_val <= 5:\n"
            "                self.render_distance = new_val\n"
            "                self.current_key = None\n"
            "                if self.enabled:\n"
            "                    self.update()\n"
            "        except Exception:\n"
            "            pass\n"
            "    def OnLeave(self, args=None):\n"
            "        self.enabled = False\n"
            "        self.update_timer = None\n"
            "        self.rendered_lines = []\n"
            "        self.current_key = None\n"
            "        self.levelId = None\n"
            "        self.localPlayerId = None\n"
            "try:\n"
            "    old_inst = getattr(sys, '_siyox_chunk_instance', None) or globals().get('_chunk_instance')\n"
            "    if old_inst is not None:\n"
            "        old_inst.render_distance = "+std::to_string(r)+"\n"
            "        old_inst.set_enabled("+std::string(enabled?"True":"False")+")\n"
            "    else:\n"
            "        inst = ChunkBorderSystem(clientApi.GetEngineNamespace(), 'ChunkBorderSystem')\n"
            "        globals()['_chunk_instance'] = inst\n"
            "        sys._siyox_chunk_instance = inst\n"
            "        inst.render_distance = "+std::to_string(r)+"\n"
            "        inst.set_enabled("+std::string(enabled?"True":"False")+")\n"
            "except Exception:\n"
            "    pass\n";
        return local_python::SubmitSource(script,"chunk_display");
    }catch(...){return false;}
}



extern "C" {
JNIEXPORT jboolean JNICALL Java_XiYue_SiyoX_Lite_data_NativePython_initialize(JNIEnv* env, jclass clazz) {
    return native_init(env, clazz);
}

JNIEXPORT jboolean JNICALL Java_XiYue_SiyoX_Lite_data_NativePython_isReady(JNIEnv* env, jclass clazz) {
    return native_ready(env, clazz);
}

JNIEXPORT jboolean JNICALL Java_XiYue_SiyoX_Lite_data_NativePython_start(JNIEnv* env, jclass clazz, jbyteArray path) {
    return native_start(env, clazz, path);
}

JNIEXPORT jbyteArray JNICALL Java_XiYue_SiyoX_Lite_data_NativePython_status(JNIEnv* env, jclass clazz) {
    return native_snapshot(env, clazz);
}

JNIEXPORT jboolean JNICALL Java_XiYue_SiyoX_Lite_data_NativePython_startup(JNIEnv* env, jclass clazz) {
    return native_startup(env, clazz);
}

JNIEXPORT jboolean JNICALL Java_XiYue_SiyoX_Lite_data_NativePython_setChunkDisplay(JNIEnv* env, jclass clazz, jboolean enabled, jint range) {
    return native_set_chunk_display(env, clazz, enabled, range);
}


JNIEXPORT jboolean JNICALL Java_SiyoXProtect_NativePython_initialize(JNIEnv* env, jclass clazz) {
    return native_init(env, clazz);
}

JNIEXPORT jboolean JNICALL Java_SiyoXProtect_NativePython_isReady(JNIEnv* env, jclass clazz) {
    return native_ready(env, clazz);
}

JNIEXPORT jboolean JNICALL Java_SiyoXProtect_NativePython_start(JNIEnv* env, jclass clazz, jbyteArray path) {
    return native_start(env, clazz, path);
}

JNIEXPORT jbyteArray JNICALL Java_SiyoXProtect_NativePython_status(JNIEnv* env, jclass clazz) {
    return native_snapshot(env, clazz);
}

JNIEXPORT jboolean JNICALL Java_SiyoXProtect_NativePython_startup(JNIEnv* env,jclass clazz){
    return native_startup(env,clazz);
}

JNIEXPORT jboolean JNICALL Java_SiyoXProtect_NativePython_setChunkDisplay(JNIEnv* env, jclass clazz, jboolean enabled, jint range) {
    return native_set_chunk_display(env, clazz, enabled, range);
}


bool RegisterPythonNatives(JavaVM* vm, JNIEnv* e) {
    const JNINativeMethod methods[] = {
        {const_cast<char*>("initialize"), const_cast<char*>("()Z"), reinterpret_cast<void*>(native_init)},
        {const_cast<char*>("isReady"), const_cast<char*>("()Z"), reinterpret_cast<void*>(native_ready)},
        {const_cast<char*>("start"), const_cast<char*>("([B)Z"), reinterpret_cast<void*>(native_start)},
        {const_cast<char*>("status"), const_cast<char*>("()[B"), reinterpret_cast<void*>(native_snapshot)},
    };

        jclass c_xy = e->FindClass("XiYue/SiyoX/Lite/data/NativePython");
    if (c_xy) {
        e->RegisterNatives(c_xy, methods, 4);
        const JNINativeMethod startup={const_cast<char*>("startup"),const_cast<char*>("()Z"),reinterpret_cast<void*>(native_startup)};
        e->RegisterNatives(c_xy,&startup,1);
        const JNINativeMethod chunkMethod={const_cast<char*>("setChunkDisplay"),const_cast<char*>("(ZI)Z"),reinterpret_cast<void*>(native_set_chunk_display)};
        e->RegisterNatives(c_xy,&chunkMethod,1);
        e->DeleteLocalRef(c_xy);
    }
    if (e->ExceptionCheck()) e->ExceptionClear();

    jclass c1 = e->FindClass("SiyoXProtect/NativePython");
    if (c1) {
        e->RegisterNatives(c1, methods, 4);
        const JNINativeMethod startup={const_cast<char*>("startup"),const_cast<char*>("()Z"),reinterpret_cast<void*>(native_startup)};
        e->RegisterNatives(c1,&startup,1);
        const JNINativeMethod chunkMethod={const_cast<char*>("setChunkDisplay"),const_cast<char*>("(ZI)Z"),reinterpret_cast<void*>(native_set_chunk_display)};
        e->RegisterNatives(c1,&chunkMethod,1);
        e->DeleteLocalRef(c1);
    }
    if (e->ExceptionCheck()) e->ExceptionClear();

    jclass c2 = e->FindClass("com/example/bedrockpython/ScriptNative");
    if (c2) {
        e->RegisterNatives(c2, methods, 4);
        e->DeleteLocalRef(c2);
    }
    if (e->ExceptionCheck()) e->ExceptionClear();

    return true;
}

}
