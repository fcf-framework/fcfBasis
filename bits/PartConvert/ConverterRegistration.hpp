#ifndef _FCF_BASIS__BITS__PART_CONVERT__CONVERT_REGISTRATION_HPP___
#define _FCF_BASIS__BITS__PART_CONVERT__CONVERT_REGISTRATION_HPP___

#include "ConverterRegistrationDecl.hpp"
#include "converterRegistrationFunction.hpp"
#include "NDetails/ConverterRegistrar.hpp"
#include "ConvertFormat.hpp"


namespace fcf{

  template <typename TDestination, typename TSource, int UnstaticCounter, typename TFormat>
  struct ConverterRegistration {
    inline ConverterRegistration() {
      NDetails::ConverterRegistrar<TDestination, TSource, UnstaticCounter, TFormat>();
    }
  };


} // fcf namespace

#endif // #ifndef _FCF_BASIS__BITS__PART_CONVERT__CONVERT_REGISTRATION_HPP___
