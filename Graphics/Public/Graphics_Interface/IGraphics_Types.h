
#pragma once

#include "dataManager/dataTypes_brii.h"
#include "String/stringID_brii.h"

namespace brii
{
  enum class GraphicsCard : BT_u8
  {
   NVIDIA,
   AMD,
   INTEL
  };

  struct GraphicsHandle
  { 
   BT_u32 id {};
   bool is_valid(){ return id != 0u; };
  };

  struct TextureHandle
  {
   BT_u32 id{}; 
   bool is_valid(){ return id != 0u; };
  };
 
  struct ShaderHandle
  {
   BT_u32 id{};
   bool is_valid(){ return id != 0u; };
  };
  
  struct FrameBufferHandle
  {
   BT_u32 id{};
   bool is_valid(){ return id != 0u; };
  };
 

  struct GPU_VramStats
  {
   BT_u64 BudgetBytes{}; //OpenGL = NVIDIA(GL_NVX_gpu_memory_info) / AMD(GL_ATI_meminfo) ///TOTAL DEDICATED MEMORY OF VRAM 
   BT_u64 currentUsageBytes{}; ///real use of bytes report to the driver/hardware
   
   BT_u64 engineTrackBytes{}; //Sum of all categories
  ///BT_u64 peakUsageBytes{}; ///used for memory monitor

   
  };

  struct GPU_DeviceInfo
  {
   ///OpenGL / Vulkan
   BT_StringID apiNameStrID{};  
   BT_StringID vendorStrID{}; 
   BT_StringID versionStrID{};
   BT_StringID rendererStrID{};
   BT_u32 max_ComputeInvocations{}; //OpenGL 4.3 
   BT_u32 max_ImageUnits{}; // OpenGL 4.2
   GraphicsCard GC_brand{};
   bool supports_SubgroupOps{}; //OpenGL = GL_KHR_shader_subgroup
   bool supports_BufferDeviceAdress{}; //OpenGL = ONLY NVIDIA(GL_NV_shader_buffer_load)
   bool supports_Int64Atomics{}; //OpenGL = ONLY NVIDIA(GL_NV_shader_atomic_int64)
   bool supports_Float16{}; //OpenGL = NVIDIA(GL_NV_gpu_shader5 | AMD(GL_AMD_gpu_shader_half_float)

   ////here futures specs for VULKAN and DIRECTX12 ULTIMATE


  }; 

}
