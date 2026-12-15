//
// Created by brii on 17/06/26.
//

#ifndef LIBS_DATATYPES_BRII_H
#define LIBS_DATATYPES_BRII_H

#define GLM_ENABLE_EXPERIMENTAL
#include "String/BriiType_string.h"
#include "Public/portability_variables.h"
#include "uniquePtr/uniquePtrT_brii.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtx/quaternion.hpp>
#include <glm/gtx/norm.hpp>
#include <iostream>
#include <type_traits>
#include <concepts>
#include <memory>
#include <vector>
#include <unordered_map>


//DATA ALIAS BriiEngine -----------------------------------

//BOOL UINT, saved for booleans in structs 
using BT_BoolStruct = uint32_t;

//------------------------------------
///TYPES UNSIGNED
using BT_u8 = uint8_t;
using BT_u16 = uint16_t;
using BT_u32 = uint32_t;
using BT_u64 = uint64_t;

///TYPES SIGNED
using BT_i8 = int8_t;
using BT_i16 = int16_t;
using BT_i32 = int32_t;
using BT_i64 = int64_t;

//FLOATS
using BT_f32 = float;
using BT_f64 = double;

//------------------------------------

//COMPONENT FLAGS
using BT_FlagsU8 = uint8_t;
using BT_FlagsU16 = uint16_t; //CHANGE THE NAME OF THIS COMPONENT FLAGS
using BT_FlagsU32 = uint32_t;
using BT_FlagsU64 = uint64_t;
using BT_FlagsInt = int;

//------------------------------------------

///CONTAINERS
//template<typename T, size_t S>
//using BR_RawArray = T[S];

template<typename T, size_t S>
using BT_Array = std::array<T, S>;

template<typename T>
using BT_Vector = std::vector<T>;

template<typename IDX, typename T>
using BT_UnorderedMap = std::unordered_map<IDX, T>;

template<typename IDX, typename T, typename HASH = std::hash<IDX>>
using BT_HashTable = std::unordered_map<IDX, T, HASH>;

////string characters
using BT_String = Brii_TypeString;
using BT_StringView = Brii_TypeStringView;
using BT_StringContID = std::wstring; ///wstring is used to save a wide range of strings characters, defined if in the future is change 

using BT_u32_String = std::u32string;

///for string localitation types
using BT_StringID_64 = uint64_t;
using BT_StringID_32 = uint32_t;

///for FileSystem
using BT_FileSystemID = int;
using BT_ios_openFlags = BT_FlagsU16;
using BT_ios_openPermFlags = BT_FlagsU64;
using BT_ios_errorFlags = BT_FlagsU16;
//using BT_FileSystem_Flags = BT_ComponentFlags64;

//SPECIFIC TYPES WINDOW
using BT_WindowID = BT_FlagsU16;
using BT_Window_Flags = BT_FlagsU64;


//SPECIFIC TYPES FOR LOCALIZATION STRING
using BT_LocStr_Flags = BT_FlagsU8;


//PORTABILITY TYPES
template<typename T>
using BT_port_voidPtr = Brii_port_voidPtr<T>;

//-----------------------------------------
using BT_ThreadID = uint64_t;
using BT_ThreadCore = long;


//------------------------------------------
///POINTERS

///SMART 
template<typename T>
using BT_UniquePtr = BT_uniquePtr_btl<T>;

template<typename T>
using BT_SharePtr = std::shared_ptr<T>;


///FUNCTION
using BT_FuncPtr_Emp = void(*)();


//-----------------------------------------
///VECTOR TYPES
using BT_Mat4 = glm::mat4;
using BT_Vec2 = glm::vec2;
using BT_Vec3 = glm::vec3;
using BT_Vec4 = glm::vec4;

//----------------------------------------------------------


//namespace flags_T
//{
 template<typename T>
 constexpr bool is_bitmask_flag = false;

//WAY OF USE----------------------------------------------------------------- 
//template<> constexpr bool is_bitmask_flag<[name_enumClass]> = true | false;
//---------------------------------------------------------------------------

 template<typename T, typename = std::enable_if_t<is_bitmask_flag<T>>>
 constexpr T operator|(T f1, T f2)
 {
  using underlying_T = std::underlying_type_t<T>; ////std::underlying_type_t -- specified for C++14, -- used to determinied the type o an enum, it quits the enum type and returns the real value determinied for the enum class, for exameple if a enum class is uint8_t, it returns this real type of valuoe
  return static_cast<T>(static_cast<underlying_T>(f1) | static_cast<underlying_T>(f2)); // real numeric operation thanks to (underlaying_T)
 }

 template<typename T, typename = std::enable_if_t<is_bitmask_flag<T>>>
 constexpr T operator&(T f1, T f2)
 {
  using underlying_T = std::underlying_type_t<T>;
  return static_cast<T>(static_cast<underlying_T>(f1) & static_cast<underlying_T>(f2));
 }

 template<typename T, typename = std::enable_if_t<is_bitmask_flag<T>>>
 constexpr bool operator&&(T f1, T f2)
 {
  using underlying_T = std::underlying_type_t<T>;
  return static_cast<bool>(static_cast<underlying_T>(f1) & static_cast<underlying_T>(f2));
 }
 
 template<typename T, typename = std::enable_if_t<is_bitmask_flag<T>>>
 constexpr bool operator !=(T f1, T f2) 
{  
 using underlying_T = std::underlying_type_t<T>;
 return static_cast<bool>(static_cast<underlying_T>(f1) != static_cast<underlying_T>(f2));
}

 template<typename T, typename = std::enable_if_t<is_bitmask_flag<T>>>
 constexpr T operator ^=(T f1, T f2)                                    //Operator (^) works like to quit(if the f1 have the flag) or add(if f1 not have the flag) a flag
{
 using underlying_T = std::underlying_type_t<T>; 
 return static_cast<T>(static_cast<underlying_T>(f1) ^ static_cast<underlying_T>(f2));
}

 template<typename T, typename = std::enable_if_t<is_bitmask_flag<T>>>
 constexpr T operator |=(T f1, T f2)
{
 using underlying_T = std::underlying_type_t<T>; 
 return static_cast<T>(static_cast<underlying_T>(f1) | static_cast<underlying_T>(f2));
}
 


 
 
//}

namespace briT
{
 struct br_4
 {
   union
   {
      float data[4]{};

      struct
      {
        float x;
        float y;
        float z;
        float w;
      };

      struct
      {
         float r;
         float g;
         float b;
         float a;
      };
   };

    br_4();
    br_4(float x, float y, float z, float w);
    br_4(float all);

    br_4 operator=(const br_4& op);
 };
}

namespace funcPtr
{
   namespace empty_func
  {
   void str_constStrAmp(std::string f1, const std::string& f2);
  }

  ///NEEDS TO SATISFY THAT THE TYPE IS FUNCTION POINTER
  template <typename T>
  constexpr bool is_func_ptr = std::is_pointer<T>::value && std::is_function<typename std::remove_pointer<T>::type>::value;
  
  //USED TO DETERMINADE IF THE TEMPLATE OF FUNCTION OR CLASS IS DETERMINATED VALUE TYPE, IN THIS CASE NEEDS TO BE A FUNCTION POINTER
  template <typename T>
  concept ptr_func_only = is_func_ptr<T>;  

  using funcDouble_uint64_t = void(*)(uint64_t&, uint64_t&);
  using func_Double_str_constUint = void(*)(std::string&, const std::string&, const unsigned int&);

  using func_str_constStrAmp = void(*) (std::string, const std::string&);
  using func_strDoubleAmp_strAmp = void(*)(std::string&&, const std::string&);
   // using func_lambdaFunc_void = void(*)(void(*)(void*), void*); /// (function, data) --> void    ///////////USE IN THE FUTURE
}

#endif //THIRDPARTY_LIBS_DATATYPES_BRII_H
