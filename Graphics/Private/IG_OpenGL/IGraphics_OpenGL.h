#ifndef IGRAPHICS_OPENGL
#define IGRAPHICS_OPENGL

#include "Settings/Settings_BriiEngine.h"
#include "Public/Graphics_Interface/IGraphics_brii.h"
#include "Public/Graphics_Interface/IGraphics_CommandList.h"
#include "Public/Graphics_Interface/IGraphics_Types.h"

#include <SDL3/SDL_video.h> ///THINK IF QUIT THIS SDL3 to prevent the combination of the platform with the Graphics

#include <unordered_set>

void insert_OpenGL_GS(brii::GraphicsSettings& graphics_settings);

class OpenGL_RHI : public Brii_RHI
{
 private:
 SDL_GLContext context_SDL3;
 brii::GPU_VramStats memoryInfo{};
 brii::GPU_DeviceInfo deviceInfo{};

 std::unordered_set<std::string> get_OpenGL_Extensions();
 void set_GpuDeviceInfo();
 ///-consult total memory of VRAM in use, memory class in application will consult the VRAM used during runtime

 public:

 OpenGL_RHI();
 ~OpenGL_RHI() override;

;

 bool Initialize_API(void* windowHandle) override;
 void destroy_RHI() override;
 void swapBuffers() override;
 
 const char* getVendorID() override;

 void insert_VRAMbudget(BT_u64 vramBudget) override;
 BT_u64 getVRAMbudget() override;
 brii::GraphicsCard getGraphicsCard() override; 

};


#endif

