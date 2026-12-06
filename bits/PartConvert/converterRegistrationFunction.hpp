#ifndef _FCF_BASIS__BITS__PART_CONVERT__CONVERTER_REGISTRATION_FUNCTION_HPP___
#define _FCF_BASIS__BITS__PART_CONVERT__CONVERTER_REGISTRATION_FUNCTION_HPP___

#include "converterRegistrationFunctionDecl.hpp"
#include "NDetails/convertWrapper.hpp"
#include "../../bits/PartType/Type.hpp"

namespace fcf{

  FCF_ATTRIBUTE_MINIMIZE_BEGIN
  template <typename TDestination, typename TSource>
  inline void FCF_ATTRIBUTE_MINIMIZE converterRegistration() {
    TypeInfo* srcti = Type<TSource>()._info;
    TypeInfo* dstti = Type<TDestination>()._info;
    srcti->converters[dstti->index] = (ConvertFunction)NDetails::convertWrapper<TDestination, TSource>;
    dstti->backConverters[srcti->index] = (ConvertFunction)NDetails::convertWrapper<TDestination, TSource>;
  }
  FCF_ATTRIBUTE_MINIMIZE_END

} // fcf namespace

#endif // #ifndef _FCF_BASIS__BITS__PART_CONVERT__CONVERTER_REGISTRATION_FUNCTION_HPP___
