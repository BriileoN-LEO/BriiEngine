
#include "IGraphics_OpenGL.h"
#include "Core_Services/CoreServices.h"
#include <glad/glad.h>

enum class OpenGL_version : BT_FlagsU32
{
 MAJOR = 4,
 MINOR = 6
};

void insert_OpenGL_GS(brii::GraphicsSettings& graphics_settings)
{
 graphics_settings.API = Brii_Renderer_API::OpenGL;	
 graphics_settings.API_majorVersion = static_cast<int>(OpenGL_version::MAJOR);
 graphics_settings.API_minorVersion = static_cast<int>(OpenGL_version::MINOR);
 graphics_settings.vsync = true;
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

 return true;
}

void OpenGL_RHI::destroy_RHI()
{
  SDL_GL_DestroyContext(context_SDL3); ////REMPLACE THIS CONTEXT OPENGL 
}

void OpenGL_RHI::swapBuffers()
{

}




