#ifndef _FCF_BASIS__BITS__PART_CONVERT__CONVERT_FUNCTION_FUNCTION_HPP___
#define _FCF_BASIS__BITS__PART_CONVERT__CONVERT_FUNCTION_FUNCTION_HPP___

#include <type_traits>
#include "../../macro.hpp"
#include "ConvertFunction.hpp"
#include "../../bits/PartType/TypeStorage.hpp"
#include "../../bits/PartType/Type.hpp"
#include "../../PartException.hpp"

namespace fcf {

  /**
   * @brief Retrieves the conversion function for the given destination and source type indices.
   *
   * @param a_destinationTypeIndex The TypeIndex of the destination type.
   * @param a_sourceTypeIndex The TypeIndex of the source type.
   * @param a_convertFormatIndex The index of the conversion format used to select the converter.
   *                             The format index can be obtained in two ways:
   *                               - by calling the static method fcf::ConvertFormatBasic<TFormat>::index();
   *                               - by passing an instance of the format class directly, since
   *                                 fcf::ConvertFormatBasic<TFormat> defines a conversion operator to FormatIndex
   *                                 (inline operator FormatIndex() const), which returns index().
   *                             Example:
   *                               @code
   *                                 ConvertFunction conv = convertFunction(dstTypeIndex, srcTypeIndex, MyConvertFormat::index(), error);
   *                                 // or implicitly through the conversion operator
   *                                 ConvertFunction conv = convertFunction(dstTypeIndex, srcTypeIndex, MyConvertFormat(), error);
   *                               @endcode
   *                             For conversions with the default format use fcf::DefaultConvertFormat::index().
   * @param a_error Error handler to capture errors if no conversion is found.
   * @return ConvertFunction The function pointer for conversion, or 0 if not found.
   * @note Overloads of this function that do not contain the a_convertFormatIndex parameter
   *       implicitly use fcf::DefaultConvertFormat::index() as the conversion format index.
   */
  FCF_BASIS_API ConvertFunction convertFunction(TypeIndex a_destinationTypeIndex, TypeIndex a_sourceTypeIndex, size_t a_convertFormatIndex, Error& a_error);

  /**
   * @brief Retrieves the conversion function for the given destination and source type indices (rvalue error).
   *
   * @param a_destinationTypeIndex The TypeIndex of the destination type.
   * @param a_sourceTypeIndex The TypeIndex of the source type.
   * @param a_error Rvalue reference to an error handler.
   * @return ConvertFunction The function pointer for conversion, or 0 if not found.
   */
  inline ConvertFunction convertFunction(TypeIndex a_destinationTypeIndex, TypeIndex a_sourceTypeIndex, size_t a_convertFormatIndex, Error&& a_error = Error{true}) {
    return convertFunction(a_destinationTypeIndex, a_sourceTypeIndex, a_convertFormatIndex, a_error);
  }

  inline ConvertFunction convertFunction(TypeIndex a_destinationTypeIndex, TypeIndex a_sourceTypeIndex, Error& a_error) {
    return convertFunction(a_destinationTypeIndex, a_sourceTypeIndex, DefaultConvertFormat(), a_error);
  }

  inline ConvertFunction convertFunction(TypeIndex a_destinationTypeIndex, TypeIndex a_sourceTypeIndex, Error&& a_error = Error{true}) {
    return convertFunction(a_destinationTypeIndex, a_sourceTypeIndex, DefaultConvertFormat(), a_error);
  }


  #ifdef FCF_BASIS_IMPLEMENTATION
    ConvertFunction convertFunction(TypeIndex a_destinationTypeIndex, TypeIndex a_sourceTypeIndex, size_t a_convertFormatIndex, Error& a_error) {
      a_destinationTypeIndex = TypeIndexConverter<>::getDataIndex(a_destinationTypeIndex);
      a_sourceTypeIndex = TypeIndexConverter<>::getDataIndex(a_sourceTypeIndex);
      do {
        const TypeInfo* pti = fcf::getTypeStorage().get(a_sourceTypeIndex);
        if (!pti) {
          break;
        }
        const ::fcf::TypeInfo::ConvertersType& converters = pti->converters; 
        if (a_convertFormatIndex >= converters.size()){
          break;
        }
        ::fcf::TypeInfo::ConvertersType::value_type::const_iterator convIt = converters[a_convertFormatIndex].find(a_destinationTypeIndex);
        if (convIt == converters[a_convertFormatIndex].end() || !convIt->second) {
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

  /**
   * @brief Retrieves the conversion function for a specific destination type using the source's TypeIndex.
   *
   * @tparam TDestination The target type.
   * @param a_sourceTypeIndex The TypeIndex of the source data.
   * @param a_convertFormatIndex The index of the conversion format used to select the converter.
   *                             It is obtained via fcf::ConvertFormatBasic<TFormat>::index() or implicitly
   *                             from an instance of the format class (conversion operator to FormatIndex).
   *                             See the description of convertFunction for details.
   * @param a_error Error handler to capture errors if no conversion is found.
   * @return ConvertFunction The function pointer for conversion, or 0 if not found.
   * @note Overloads without this parameter implicitly use fcf::DefaultConvertFormat::index().
   */
  template <typename TDestination>
  ConvertFunction convertFunctionBySourceIndex(TypeIndex a_sourceTypeIndex, size_t a_convertFormatIndex, Error& a_error){
    a_sourceTypeIndex = TypeIndexConverter<>::getDataIndex(a_sourceTypeIndex);
    const ::fcf::TypeInfo::ConvertersType& converters = Type<TDestination>().backConverters(); 

    do {
      if (a_convertFormatIndex >= converters.size()) {
        break;
      }
      ::fcf::TypeInfo::ConvertersType::value_type::const_iterator convIt = converters[a_convertFormatIndex].find(a_sourceTypeIndex);
      if (convIt == converters[a_convertFormatIndex].end() || !convIt->second) {
        break;
      }
      return (ConvertFunction)convIt->second;
    } while(false);

    const TypeInfo* destinationTypeInfo = Type<TDestination>().typeInfo();
    const TypeInfo* sourceTypeInfo = getTypeInfo(a_sourceTypeIndex, 0);
    const char*     sourceTypeName = sourceTypeInfo ? sourceTypeInfo->name.c_str() : "(Invalid type index)";
    a_error.raise<ConversionNotFoundException>(__FILE__, __LINE__, destinationTypeInfo->name, sourceTypeName);
    return (ConvertFunction)0;
  }

  /**
   * @brief Retrieves the conversion function for a specific destination type using the source's TypeIndex (rvalue error).
   *
   * @tparam TDestination The target type.
   * @param a_sourceTypeIndex The TypeIndex of the source data.
   * @param a_error Rvalue reference to an error handler.
   * @return ConvertFunction The function pointer for conversion, or 0 if not found.
   */
  template <typename TDestination>
  inline ConvertFunction convertFunctionBySourceIndex(TypeIndex a_sourceTypeIndex, size_t a_convertFormatIndex, Error&& a_error = Error{true}){
    return convertFunctionBySourceIndex<TDestination>(a_sourceTypeIndex, a_convertFormatIndex, a_error);
  }

  template <typename TDestination>
  inline ConvertFunction convertFunctionBySourceIndex(TypeIndex a_sourceTypeIndex, Error& a_error){
    return convertFunctionBySourceIndex<TDestination>(a_sourceTypeIndex, DefaultConvertFormat(), a_error);
  }

  template <typename TDestination>
  inline ConvertFunction convertFunctionBySourceIndex(TypeIndex a_sourceTypeIndex, Error&& a_error = Error{true}){
    return convertFunctionBySourceIndex<TDestination>(a_sourceTypeIndex, DefaultConvertFormat(), a_error);
  }
 
  /**
   * @brief Retrieves the conversion function for a specific source type using the destination's TypeIndex.
   *
   * @tparam TSource The source type.
   * @param a_destinationTypeIndex The TypeIndex of the destination data.
   * @param a_convertFormatIndex The index of the conversion format used to select the converter.
   *                             It is obtained via fcf::ConvertFormatBasic<TFormat>::index() or implicitly
   *                             from an instance of the format class (conversion operator to FormatIndex).
   *                             See the description of convertFunction for details.
   * @param a_error Error handler to capture errors if no conversion is found.
   * @return ConvertFunction The function pointer for conversion, or 0 if not found.
   * @note Overloads without this parameter implicitly use fcf::DefaultConvertFormat::index().
   */
  template <typename TSource>
  ConvertFunction convertFunctionByDestinationIndex(TypeIndex a_destinationTypeIndex, size_t a_convertFormatIndex, Error& a_error){
    a_destinationTypeIndex = TypeIndexConverter<>::getDataIndex(a_destinationTypeIndex);
    const ::fcf::TypeInfo::ConvertersType& converters = Type<TSource>().converters(); 

    do {
      if (a_convertFormatIndex >= converters.size()) {
        break;
      }
      ::fcf::TypeInfo::ConvertersType::value_type::const_iterator convIt = converters[a_convertFormatIndex].find(a_destinationTypeIndex);
      if (convIt == converters[a_convertFormatIndex].end() || !convIt->second) {
        break;
      }
      return (ConvertFunction)convIt->second;
    } while(false);

    const TypeInfo* destinationTypeInfo = getTypeInfo(a_destinationTypeIndex, 0);
    const char*     destinationTypeName = destinationTypeInfo ? destinationTypeInfo->name.c_str() : "(Invalid type index)";
    const TypeInfo* sourceTypeInfo = Type<TSource>().typeInfo();
    a_error.raise<ConversionNotFoundException>(__FILE__, __LINE__, destinationTypeName, sourceTypeInfo->name);
    return (ConvertFunction)0;
  }

  /**
   * @brief Retrieves the conversion function for a specific source type using the destination's TypeIndex (rvalue error).
   *
   * @tparam TSource The source type.
   * @param a_destinationTypeIndex The TypeIndex of the destination data.
   * @param a_error Rvalue reference to an error handler.
   * @return ConvertFunction The function pointer for conversion, or 0 if not found.
   */
  template <typename TSource>
  inline ConvertFunction convertFunctionByDestinationIndex(TypeIndex a_destinationTypeIndex, size_t a_convertFormatIndex, Error&& a_error = Error{true}) {
    return convertFunctionByDestinationIndex<TSource>(a_destinationTypeIndex, a_convertFormatIndex, a_error);
  }

  template <typename TSource>
  inline ConvertFunction convertFunctionByDestinationIndex(TypeIndex a_destinationTypeIndex, Error& a_error){
    return convertFunctionByDestinationIndex<TSource>(a_destinationTypeIndex, DefaultConvertFormat(), a_error);
  }

  template <typename TSource>
  inline ConvertFunction convertFunctionByDestinationIndex(TypeIndex a_destinationTypeIndex, Error&& a_error = Error{true}) {
    return convertFunctionByDestinationIndex<TSource>(a_destinationTypeIndex, DefaultConvertFormat(), a_error);
  }
 
} // fcf namespace

#endif // #ifndef _FCF_BASIS__BITS__PART_CONVERT__CONVERT_FUNCTION_FUNCTION_HPP___
