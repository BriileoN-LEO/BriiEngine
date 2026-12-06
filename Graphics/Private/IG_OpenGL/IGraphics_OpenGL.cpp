
#include "IGraphics_OpenGL.h"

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


void OpenGL_RHI::Initialize_API(void* windowHandle)
{
 SDL_Window* window {static_cast<SDL_Window*>(windowHandle)};
 context_SDL3 = SDL_GL_CreateContext(window);  
}
void OpenGL_RHI::destroy_RHI()
{
  SDL_GL_DestroyContext(context_SDL3); ////REMPLACE THIS CONTEXT OPENGL 
}






