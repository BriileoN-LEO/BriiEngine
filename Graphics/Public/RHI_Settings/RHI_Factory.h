#ifndef RHI_ENGINE_BRII
#define RHI_ENGINE_BRII 

#include "Settings/Settings_BriiEngine.h"
#include "Public/Graphics_Interface/IGraphics_brii.h"  
#include "Public/Graphics_Interface/IGraphics_Types.h"

namespace brii
{
 brii::GraphicsSettings predifined_GraphicsSettings();
 void create_API_RHI(Brii_RHI* RHI, GraphicsSettings& graphics_SetIn, Brii_Renderer_API API);
 BF_WindowSet::windowFlags map_windowFlag_RHI(Brii_Renderer_API API);

}
 
///DELETE 
namespace brii_rhi
{ 
 /// brii::GraphicsSettings predifined_GraphicsSettings();
}




#endif //RHI_ENGINE_BRII
