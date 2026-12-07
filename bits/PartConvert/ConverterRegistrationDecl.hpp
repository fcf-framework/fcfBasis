#ifndef _FCF_BASIS__BITS__PART_CONVERT__CONVERT_REGISTRATION_DEFINITION_HPP___
#define _FCF_BASIS__BITS__PART_CONVERT__CONVERT_REGISTRATION_DEFINITION_HPP___

#include "ConvertFormatDecl.hpp"

namespace fcf{

  template <typename TDestination, typename TSource, int UnstaticCounter, typename TFormat = DefaultConvertFormat>
  struct ConverterRegistration;

} // fcf namespace

#endif // #ifndef _FCF_BASIS__BITS__PART_CONVERT__CONVERT_REGISTRATION_DEFINITION_HPP___
