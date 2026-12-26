#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <reshade.hpp>
#include <cstdint>
#include <cstdio>
#include <mutex>
#include <string>
#include <unordered_map>
#include <cstdarg>
using namespace reshade::api;

extern "C" __declspec(dllexport) const char *NAME = "Gughech Village Diagnostics";
extern "C" __declspec(dllexport) const char *DESCRIPTION = "Read-only DX12 frame and render-target diagnostics for Resident Evil Village.";

namespace {
std::mutex mx;
FILE *logfile = nullptr;
uint64_t frame_no=0, draws=0, indexed=0, dispatches=0, target_binds=0, resource_count=0, view_count=0, pipeline_count=0, target_lines=0;
struct ResourceInfo { uint32_t w=0,h=0,fmt=0,samples=0,usage=0; };
std::unordered_map<uint64_t,ResourceInfo> resources;
std::unordered_map<uint64_t,uint64_t> views;
std::unordered_map<uint64_t,uint64_t> shader_hashes;
std::unordered_map<command_list*,uint64_t> bound_pipelines;

bool dx12(device*d){return d && d->get_api()==device_api::d3d12;}
uint64_t hash_bytes(const void*p,size_t n){auto b=(const uint8_t*)p;uint64_t h=14695981039346656037ull;for(size_t i=0;i<n;i++){h^=b[i];h*=1099511628211ull;}return h;}
void log(const char*fmt,...){if(!logfile)return;va_list a;va_start(a,fmt);vfprintf(logfile,fmt,a);va_end(a);fputc('\n',logfile);fflush(logfile);}
void open_log(){wchar_t p[MAX_PATH]={};DWORD n=GetModuleFileNameW(nullptr,p,MAX_PATH);if(!n||n>=MAX_PATH)return;std::wstring d(p,n);auto s=d.find_last_of(L"\\/");if(s!=std::wstring::npos)d.resize(s+1);logfile=_wfopen((d+L"Gughech-Village-Diagnostics.log").c_str(),L"w");if(logfile)log("Gughech Village Diagnostics 0.1.0 | READ-ONLY; no GPU writes or effect injection");}
void init_device(device*d){std::lock_guard<std::mutex>l(mx);log("DEVICE api=%u (DX12=%u)",(unsigned)d->get_api(),(unsigned)device_api::d3d12);}
void init_resource(device*d,const resource_desc&r,const subresource_data*,resource_usage state,resource h){
 if(!dx12(d)||r.type!=resource_type::texture_2d)return;
 ResourceInfo x{r.texture.width,r.texture.height,(uint32_t)r.texture.format,r.texture.samples,(uint32_t)r.usage};
 std::lock_guard<std::mutex>l(mx);resources[h.handle]=x;++resource_count;
 if(x.w>=640&&x.h>=360&&resource_count<=12000)log("RESOURCE id=%016llX size=%ux%u fmt=%u samples=%u usage=0x%X initial=0x%X",(unsigned long long)h.handle,x.w,x.h,x.fmt,x.samples,x.usage,(unsigned)state);
}
void destroy_resource(device*d,resource r){if(!dx12(d))return;std::lock_guard<std::mutex>l(mx);resources.erase(r.handle);}
void init_view(device*d,resource r,resource_usage usage,const resource_view_desc&v,resource_view h){
 if(!dx12(d))return;std::lock_guard<std::mutex>l(mx);auto it=resources.find(r.handle);if(it==resources.end())return;views[h.handle]=r.handle;++view_count;
 const auto&x=it->second;if(x.w>=640&&x.h>=360&&view_count<=24000)log("VIEW id=%016llX resource=%016llX view_fmt=%u usage=0x%X size=%ux%u",(unsigned long long)h.handle,(unsigned long long)r.handle,(unsigned)v.format,(unsigned)usage,x.w,x.h);
}
void destroy_view(device*d,resource_view v){if(!dx12(d))return;std::lock_guard<std::mutex>l(mx);views.erase(v.handle);}
void init_pipeline(device*d,pipeline_layout,uint32_t n,const pipeline_subobject*s,pipeline p){
 if(!dx12(d)||!s)return;uint64_t h=0;const char*stage="OTHER";
 for(uint32_t i=0;i<n&&!h;i++){if(s[i].type!=pipeline_subobject_type::pixel_shader&&s[i].type!=pipeline_subobject_type::compute_shader)continue;auto a=(const shader_desc*)s[i].data;if(!a)continue;for(uint32_t j=0;j<s[i].count;j++)if(a[j].code&&a[j].code_size){h=hash_bytes(a[j].code,a[j].code_size);stage=s[i].type==pipeline_subobject_type::pixel_shader?"PS":"CS";break;}}
 std::lock_guard<std::mutex>l(mx);++pipeline_count;if(h){shader_hashes[p.handle]=h;if(pipeline_count<=12000)log("PIPELINE id=%016llX stage=%s shader_hash=%016llX",(unsigned long long)p.handle,stage,(unsigned long long)h);}
}
void destroy_pipeline(device*d,pipeline p){if(!dx12(d))return;std::lock_guard<std::mutex>l(mx);shader_hashes.erase(p.handle);}
void bind_pipeline(command_list*c,pipeline_stage,pipeline p){if(!dx12(c->get_device()))return;std::lock_guard<std::mutex>l(mx);bound_pipelines[c]=p.handle;}
void bind_targets(command_list*c,uint32_t n,const resource_view*rtvs,resource_view dsv){
 if(!dx12(c->get_device()))return;std::lock_guard<std::mutex>l(mx);++target_binds;if(target_lines>=20000)return;
 uint64_t p=bound_pipelines[c];auto sh=shader_hashes.find(p);
 for(uint32_t i=0;i<n&&rtvs;i++){auto v=views.find(rtvs[i].handle);if(v==views.end())continue;auto r=resources.find(v->second);if(r==resources.end()||r->second.w<640||r->second.h<360)continue;const auto&x=r->second;++target_lines;log("TARGET frame=%llu list=%p pipe=%016llX shader=%016llX slot=%u res=%016llX size=%ux%u fmt=%u samples=%u",(unsigned long long)frame_no,c,(unsigned long long)p,(unsigned long long)(sh==shader_hashes.end()?0:sh->second),i,(unsigned long long)v->second,x.w,x.h,x.fmt,x.samples);}
 if(dsv.handle){auto v=views.find(dsv.handle);if(v!=views.end()){auto r=resources.find(v->second);if(r!=resources.end()&&r->second.w>=640&&r->second.h>=360){const auto&x=r->second;++target_lines;log("DEPTH frame=%llu list=%p res=%016llX size=%ux%u fmt=%u samples=%u",(unsigned long long)frame_no,c,(unsigned long long)v->second,x.w,x.h,x.fmt,x.samples);}}}
}
bool draw(command_list*c,uint32_t,uint32_t,uint32_t,uint32_t){if(dx12(c->get_device())){std::lock_guard<std::mutex>l(mx);++draws;}return false;}
bool draw_indexed(command_list*c,uint32_t,uint32_t,uint32_t,int32_t,uint32_t){if(dx12(c->get_device())){std::lock_guard<std::mutex>l(mx);++indexed;}return false;}
bool dispatch(command_list*c,uint32_t,uint32_t,uint32_t){if(dx12(c->get_device())){std::lock_guard<std::mutex>l(mx);++dispatches;}return false;}
void present(effect_runtime*r){if(!r||!dx12(r->get_device()))return;std::lock_guard<std::mutex>l(mx);++frame_no;if(frame_no<=5||frame_no%300==0)log("FRAME %llu draws=%llu indexed=%llu dispatch=%llu target_binds=%llu resources=%llu views=%llu pipelines=%llu",(unsigned long long)frame_no,(unsigned long long)draws,(unsigned long long)indexed,(unsigned long long)dispatches,(unsigned long long)target_binds,(unsigned long long)resource_count,(unsigned long long)view_count,(unsigned long long)pipeline_count);draws=indexed=dispatches=target_binds=0;}
}
BOOL APIENTRY DllMain(HMODULE m,DWORD reason,LPVOID){
 if(reason==DLL_PROCESS_ATTACH){open_log();if(!reshade::register_addon(m)){if(logfile){fclose(logfile);logfile=nullptr;}return FALSE;}
 reshade::register_event<reshade::addon_event::init_device>(init_device);
 reshade::register_event<reshade::addon_event::init_resource>(init_resource);
 reshade::register_event<reshade::addon_event::destroy_resource>(destroy_resource);
 reshade::register_event<reshade::addon_event::init_resource_view>(init_view);
 reshade::register_event<reshade::addon_event::destroy_resource_view>(destroy_view);
 reshade::register_event<reshade::addon_event::init_pipeline>(init_pipeline);
 reshade::register_event<reshade::addon_event::destroy_pipeline>(destroy_pipeline);
 reshade::register_event<reshade::addon_event::bind_pipeline>(bind_pipeline);
 reshade::register_event<reshade::addon_event::bind_render_targets_and_depth_stencil>(bind_targets);
 reshade::register_event<reshade::addon_event::draw>(draw);
 reshade::register_event<reshade::addon_event::draw_indexed>(draw_indexed);
 reshade::register_event<reshade::addon_event::dispatch>(dispatch);
 reshade::register_event<reshade::addon_event::reshade_present>(present);
 }else if(reason==DLL_PROCESS_DETACH){reshade::unregister_addon(m);if(logfile){std::lock_guard<std::mutex>l(mx);log("UNLOAD frames=%llu",(unsigned long long)frame_no);fclose(logfile);logfile=nullptr;}}
 return TRUE;
}
