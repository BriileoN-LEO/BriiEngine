
#include "IGraphics_OpenGL.h"
#include "Core_Services/CoreServices.h"
#include "Localization/Public/LocStr_Calls.h"
#include "Public/MemoryManager.h"
#include <glad/glad.h>

#ifndef GL_GPU_MEMORY_INFO_DEDICATE_VIDMEM_NVX
 #define GL_GPU_MEMORY_INFO_DEDICATED_VIDMEM_NVX 0x9047
#endif

#ifndef GL_GPU_MEMORY_INFO_CURRENT_AVAILABLE_VIDMEM_NVX
 #define GL_GPU_MEMORY_INFO_CURRENT_AVAILABLE_VIDMEM_NVX 0x9049
#endif

#ifndef GL_TEXTURE_FREE_MEMORY_ATI
 #define GL_TEXTURE_FREE_MEMORY_ATI 0x87FC 
#endif 



enum class OpenGL_version : BT_FlagsU32
{
 MAJOR = 4,
 MINOR = 6
};

static const char* vendorName_to_StrID(const unsigned char* vendorStr)
{
 BT_String str {reinterpret_cast<const char*>(vendorStr)}; 

 if(str.find("NVIDIA") != -1)
 {
  return "0x10de";
 }

 if((str.find("AMD") != -1) || (str.find("ATI") != -1))
 {
  return "0x1002";
 }
 
 if(str.find("Intel") != -1)
 {
  return "0x8086";
 }
  
 return nullptr;
};

void insert_OpenGL_GS(brii::GraphicsSettings& graphics_settings)
{
 graphics_settings.API = Brii_Renderer_API::OpenGL;	
 graphics_settings.API_majorVersion = static_cast<int>(OpenGL_version::MAJOR);
 graphics_settings.API_minorVersion = static_cast<int>(OpenGL_version::MINOR);
 graphics_settings.vsync = true;
}

std::unordered_set<std::string> OpenGL_RHI::get_OpenGL_Extensions()
{
 GLint n_Extensions{};
 glGetIntegerv(GL_NUM_EXTENSIONS, &n_Extensions);
 
  if(n_Extensions <= 0)
 {
  return std::unordered_set<std::string>();
 }

 std::unordered_set<std::string> str_extensions;
 str_extensions.reserve(static_cast<size_t>(n_Extensions));
 
 for(GLuint i = 0; i < n_Extensions; i++)
 {
  const auto* ext { reinterpret_cast<const char*>(glGetStringi(GL_EXTENSIONS, i)) };
  if(ext)
  { 
   str_extensions.emplace(ext);
  }
 } 
 
 return str_extensions;
}

void OpenGL_RHI::set_GpuDeviceInfo()
{

 deviceInfo.apiNameStrID = brii::save_str_hash("OpenGL", BF_locString::RHI_str_t);
 deviceInfo.rendererStrID = brii::save_str_hash(BT_String(reinterpret_cast<const char*>(glGetString(GL_RENDERER))), BF_locString::RHI_str_t);
 deviceInfo.vendorStrID = brii::save_str_hash(BT_String(reinterpret_cast<const char*>(glGetString(GL_VENDOR))), BF_locString::RHI_str_t);
 deviceInfo.versionStrID = brii::save_str_hash(BT_String(reinterpret_cast<const char*>(glGetString(GL_VERSION))), BF_locString::RHI_str_t);

 GLint glMajor{};
 GLint glMinor{};

 glGetIntegerv(GL_MAJOR_VERSION, &glMajor);
 glGetIntegerv(GL_MINOR_VERSION, &glMinor);

 bool has42v{};
 bool has43vñ{};

 if(glMajor == 4) 
 {
  if(glMinor > 2)
  {
   GLint maxComputeInvocations{};
   glGetIntegerv(GL_MAX_COMPUTE_WORK_GROUP_INVOCATIONS, &maxComputeInvocations); 
   deviceInfo.max_ComputeInvocations = static_cast<BT_u32>((maxComputeInvocations > 0) ? maxComputeInvocations : 0u);
  
   GLint maxImageUnits{};
   glGetIntegerv(GL_MAX_IMAGE_UNITS, &maxImageUnits);
   deviceInfo.max_ImageUnits = static_cast<BT_u32>((maxImageUnits > 0) ? maxImageUnits : 0u);
  }

  else if(glMinor == 2)
  {
   GLint maxImageUnits{};
   glGetIntegerv(GL_MAX_IMAGE_UNITS, &maxImageUnits);
   deviceInfo.max_ImageUnits = static_cast<BT_u32>((maxImageUnits > 0) ? maxImageUnits : 0u);
  }
 }

////MEMORY VRAM INFO////

 const auto extOpenGL { get_OpenGL_Extensions() };
 auto hasExt = [&extOpenGL](const char* ext) -> bool
 { return extOpenGL.find(ext) != extOpenGL.end(); };


 //INFO of VRAM in NVIDIA cards
 if(hasExt("GL_NVX_gpu_memory_info"))
 {
  deviceInfo.GC_brand = brii::GraphicsCard::NVIDIA;
  memoryInfo.BudgetBytes = getVRAMbudget();
 }

  //INFO of VRAM in AMD cards
 
 else if(hasExt("GL_ATI_meminfo"))
 {
  deviceInfo.GC_brand = brii::GraphicsCard::AMD;  
  /*
  GLint memInfoKB[4]{};
  glGetIntegerv(GL_TEXTURE_FREE_MEMORY_ATI, memInfoKB);
  if(memInfoKB[0] > 0)
  {
   devInf.vram_stats.VRAM_BudgetBytes = static_cast<BT_u64>(memInfoKB[0]) * 1024ULL;
  } 
  */
 }

 else
 {
  deviceInfo.GC_brand = brii::GraphicsCard::INTEL;
 }
 
 deviceInfo.supports_SubgroupOps = hasExt("GL_KHR_shader_subgroup");
 deviceInfo.supports_Int64Atomics = hasExt("GL_NV_shader_atomic_int64");
 deviceInfo.supports_Float16 = hasExt("GL_NV_gpu_shader5") || hasExt("GL_AMD_gpu_shader_half_float");
 deviceInfo.supports_BufferDeviceAdress = false;

 ////CONTINUE HERE 28/12/2026
 ///create the functions to read the files from the Memory_Monitor to consult the files from memory in Linux
 ///see the next steps in to initialize the RHI and see if the next steps the memory are involve, to invoke an special function to consult the memory monitor and not make the consult after the initizalization in the Application_PC.cpp

 ///implement the other device info variables from the extensions of OpenGL

 ///CONTINUE HERE 
 ///make the iterator class for iterate in directories, continue making it in FileSystem, WRITE THE DIRECTORY ERRORS IN getErrorDir
 ///insert this iterator to complete the function of QuerySystemVRAMFallbackBytes()
 ///complete the device info
 ///Write the function QuerySystemVRAMFallbackBytes() and write the function of the fileSystem of the PathStatus

}

OpenGL_RHI::OpenGL_RHI(){};
OpenGL_RHI::~OpenGL_RHI(){};


bool OpenGL_RHI::Initialize_API(void* windowHandle)
{
 SDL_Window* window {static_cast<SDL_Window*>(windowHandle)};
 context_SDL3 = SDL_GL_CreateContext(window); 

 if(context_SDL3 == nullptr)
 {
  BRII_LOG_ERROR(BF_log::rhi_t, BT_String("wrong context creation of OpenGL | SDL_error = ") + SDL_GetError());
  return false; 
  // assert(contextOpenGl != nullptr);
 }

 SDL_GL_SetSwapInterval(1); ///TEMPORAL
 ///
 if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress)) //Inializador de glad
 {
   BRII_LOG_ERROR(BF_log::rhi_t, BT_String("not load the glad for OpenGL | SDL_error = ") + SDL_GetError());
  return false;
 }

 set_GpuDeviceInfo();
 

 return true;
}

void OpenGL_RHI::destroy_RHI()
{
  SDL_GL_DestroyContext(context_SDL3); ////REMPLACE THIS CONTEXT OPENGL 
}

void OpenGL_RHI::swapBuffers()
{

}

const char* OpenGL_RHI::getVendorID()
{
 return vendorName_to_StrID(glGetString(GL_VENDOR));  

}

BT_u64 OpenGL_RHI::getVRAMbudget()
{
  GLint memKB{}; ///Number of kilo byres available in the video card memory

  glGetIntegerv(GL_GPU_MEMORY_INFO_DEDICATED_VIDMEM_NVX, &memKB);  
  if(memKB > 0)
  {
   return static_cast<BT_u64>(memKB) * 1024ULL;
  }

 return 0;
}

brii::GraphicsCard OpenGL_RHI::getGraphicsCard()
{
 return deviceInfo.GC_brand;
}


