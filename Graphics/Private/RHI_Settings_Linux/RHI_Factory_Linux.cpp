//LINUX
//Description specifications:
//*The unique API Available = OpenGL, Vulkan

//ENGINE HEADERS
#include "Private/IG_OpenGL/IGraphics_OpenGL.h"
#include "Public/RHI_Settings/RHI_Factory.h"



namespace brii
{
 
 brii::GraphicsSettings predifined_GraphicsSettings()
 { 
  GraphicsSettings GS{};
  insert_OpenGL_GS(GS);
  return GS;
 }

 void create_API_RHI(Brii_RHI* RHI, GraphicsSettings& graphics_SetIn, Brii_Renderer_API API)
 {
  switch (API)
 {
  case (Brii_Renderer_API::OpenGL) :
   {
    RHI = new OpenGL_RHI();
    insert_OpenGL_GS(graphics_SetIn);
    return; 
   }
  
  case (Brii_Renderer_API::Vulkan) :
   {
   std::cout << "Vulkan API is not available\n";
    return;
   }

  case (Brii_Renderer_API::DirectX12) :
  {
    std::cout << "DirectX12 is not available in Linux";
  }

   case (Brii_Renderer_API::Metal) :
  {
    std::cout << "Metal is not available in Linux";
  }
 }
  
 }

 BF_WindowSet::windowFlags map_windowFlag_RHI(Brii_Renderer_API API)
 {
  if(API == Brii_Renderer_API::OpenGL)
  {
   return BF_WindowSet::window_OpenGL_F;
  }
  ///ADD Vulkan in the future
  
  return BF_WindowSet::window_OpenGL_F;
 }

}






/*
namespace brii_rhi
{ 
  brii::GraphicsSettings predifined_GraphicsSettings()
 {
  return brii::GraphicsSettings
  { 
   BF_EngineSet::OpenGL_API, ///RHI API
   4, ///MAJOR 
   6  ///MINOR
  };
 }
}*/


