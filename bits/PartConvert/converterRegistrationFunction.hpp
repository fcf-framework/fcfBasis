#ifndef _FCF_BASIS__BITS__PART_CONVERT__CONVERTER_REGISTRATION_FUNCTION_HPP___
#define _FCF_BASIS__BITS__PART_CONVERT__CONVERTER_REGISTRATION_FUNCTION_HPP___

#include "converterRegistrationFunctionDecl.hpp"
#include "NDetails/convertWrapper.hpp"
#include "../../bits/PartType/Type.hpp"

namespace fcf{

  FCF_ATTRIBUTE_MINIMIZE_BEGIN
  template <typename TDestination, typename TSource, typename TFormat>
  inline void FCF_ATTRIBUTE_MINIMIZE converterRegistration() {
    TypeInfo* srcti = Type<TSource>()._info;
    TypeInfo* dstti = Type<TDestination>()._info;
    if (TFormat::index() >= srcti->converters.size()) {
      srcti->converters.resize(TFormat::index()+1);
    }
    if (TFormat::index() >= dstti->backConverters.size()) {
      dstti->backConverters.resize(TFormat::index()+1);
    }
    srcti->converters[TFormat()][dstti->index] = (ConvertFunction)NDetails::convertWrapper<TDestination, TSource, TFormat>;
    dstti->backConverters[TFormat()][srcti->index] = (ConvertFunction)NDetails::convertWrapper<TDestination, TSource, TFormat>;
  }
  FCF_ATTRIBUTE_MINIMIZE_END

} // fcf namespace

#endif // #ifndef _FCF_BASIS__BITS__PART_CONVERT__CONVERTER_REGISTRATION_FUNCTION_HPP___
