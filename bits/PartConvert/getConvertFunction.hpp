#ifndef _FCF_BASIS__BITS__PART_CONVERT__GET_CONVERT_FUNCTION_HPP___
#define _FCF_BASIS__BITS__PART_CONVERT__GET_CONVERT_FUNCTION_HPP___

#include <type_traits>
#include "../../macro.hpp"
#include "ConvertFunction.hpp"
#include "../../bits/PartType/TypeStorage.hpp"
#include "../../bits/PartType/Type.hpp"
#include "../../PartException.hpp"

namespace fcf {

  FCF_BASIS_API ConvertFunction getConversion(TypeIndex a_destinationTypeIndex, TypeIndex a_sourceTypeIndex, Error& a_error);

  inline ConvertFunction getConversion(TypeIndex a_destinationTypeIndex, TypeIndex a_sourceTypeIndex, Error&& a_error = Error{true}) {
    return getConversion(a_destinationTypeIndex, a_sourceTypeIndex, a_error);
  }

  #ifdef FCF_BASIS_IMPLEMENTATION
    ConvertFunction getConversion(TypeIndex a_destinationTypeIndex, TypeIndex a_sourceTypeIndex, Error& a_error) {
      a_destinationTypeIndex = TypeIndexConverter<>::getDataIndex(a_destinationTypeIndex);
      a_sourceTypeIndex = TypeIndexConverter<>::getDataIndex(a_sourceTypeIndex);
      do {
        const TypeInfo* pti = fcf::getTypeStorage().get(a_sourceTypeIndex);
        if (!pti)
          break;
        const ::fcf::TypeInfo::ConvertersType& converters = pti->converters; 
        ::fcf::TypeInfo::ConvertersType::const_iterator convIt = converters.find(a_destinationTypeIndex);
        if (convIt == converters.end()) {
          break;
        }
        return (ConvertFunction)convIt->second;
      } while(false);
      const TypeInfo* destinationTypeInfo = getTypeInfo(a_destinationTypeIndex, 0);
      const char*     destinationTypeName = destinationTypeInfo ? destinationTypeInfo->name.c_str() : "(Invalid type index)";
      const TypeInfo* sourceTypeInfo = getTypeInfo(a_sourceTypeIndex, 0);
      const char*     sourceTypeName = sourceTypeInfo ? sourceTypeInfo->name.c_str() : "(Invalid type index)";
      a_error.raise<ConversionNotFoundException>(__FILE__, __LINE__, destinationTypeName, sourceTypeName);
      return (ConvertFunction)0;
    }
  #endif



  template <typename TDestination>
  ConvertFunction getConvertFunctionBySourceIndex(TypeIndex a_sourceTypeIndex, Error& a_error){
    a_sourceTypeIndex = TypeIndexConverter<>::getDataIndex(a_sourceTypeIndex);
    const ::fcf::TypeInfo::ConvertersType& converters = Type<TDestination>().backConverters(); 
    ::fcf::TypeInfo::ConvertersType::const_iterator convIt = converters.find(a_sourceTypeIndex);
    if (convIt == converters.end()) {
      const TypeInfo* destinationTypeInfo = Type<TDestination>().typeInfo();
      const TypeInfo* sourceTypeInfo = getTypeInfo(a_sourceTypeIndex, 0);
      const char*     sourceTypeName = sourceTypeInfo ? sourceTypeInfo->name.c_str() : "(Invalid type index)";
      a_error.raise<ConversionNotFoundException>(__FILE__, __LINE__, destinationTypeInfo->name, sourceTypeName);
      return (ConvertFunction)0;
    }
    return (ConvertFunction)convIt->second;
  }

  template <typename TDestination>
  inline ConvertFunction getConvertFunctionBySourceIndex(TypeIndex a_sourceTypeIndex, Error&& a_error = Error{true}){
    return getConvertFunctionBySourceIndex<TDestination>(a_sourceTypeIndex, a_error);
  }



  template <typename TSource>
  ConvertFunction getConvertFunctionByDestinationIndex(TypeIndex a_destinationTypeIndex, Error& a_error){
    a_destinationTypeIndex = TypeIndexConverter<>::getDataIndex(a_destinationTypeIndex);
    const ::fcf::TypeInfo::ConvertersType& converters = Type<TSource>().converters(); 
    ::fcf::TypeInfo::ConvertersType::const_iterator convIt = converters.find(a_destinationTypeIndex);
    if (convIt == converters.end()) {
      const TypeInfo* destinationTypeInfo = getTypeInfo(a_destinationTypeIndex, 0);
      const char*     destinationTypeName = destinationTypeInfo ? destinationTypeInfo->name.c_str() : "(Invalid type index)";
      const TypeInfo* sourceTypeInfo = Type<TSource>().typeInfo();
      a_error.raise<ConversionNotFoundException>(__FILE__, __LINE__, destinationTypeName, sourceTypeInfo->name);
      return (ConvertFunction)0;
    }
    return (ConvertFunction)convIt->second;
  }

  template <typename TSource>
  inline ConvertFunction getConvertFunctionByDestinationIndex(TypeIndex a_destinationTypeIndex, Error&& a_error = Error{true}) {
    return getConvertFunctionByDestinationIndex<TSource>(a_destinationTypeIndex, a_error);
  }


} // fcf namespace

#endif // #ifndef _FCF_BASIS__BITS__PART_CONVERT__GET_CONVERT_FUNCTION_HPP___
