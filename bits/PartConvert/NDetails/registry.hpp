#ifndef _FCF_BASIS__BITS__PART_CONVERT__NDETAILS__REGISTRY_HPP___
#define _FCF_BASIS__BITS__PART_CONVERT__NDETAILS__REGISTRY_HPP___

#include "../ConverterRegistration.hpp"
#include "../ConvertFormat.hpp"

namespace fcf {
  struct  BuiltinConverterGroup {
  };

  struct  IntegerPointerConverterGroup {
  };

  struct  BoolStringConverterGroup {
  };
} // fcf namespace

FCF_TYPE_REGISTRATION(fcf::DefaultConvertFormat, "fcf::DefaultConvertFormat", 0);

FCF_CONVERTER_GROUP_APPEND_TYPE(BuiltinConverterGroup, char);
FCF_CONVERTER_GROUP_APPEND_TYPE(BuiltinConverterGroup, const char*, true, false);
FCF_CONVERTER_GROUP_APPEND_TYPE(BuiltinConverterGroup, char*, true, false);
FCF_CONVERTER_GROUP_APPEND_TYPE(BuiltinConverterGroup, unsigned char);
FCF_CONVERTER_GROUP_APPEND_TYPE(BuiltinConverterGroup, short);
FCF_CONVERTER_GROUP_APPEND_TYPE(BuiltinConverterGroup, unsigned short);
FCF_CONVERTER_GROUP_APPEND_TYPE(BuiltinConverterGroup, int);
FCF_CONVERTER_GROUP_APPEND_TYPE(BuiltinConverterGroup, unsigned int);
FCF_CONVERTER_GROUP_APPEND_TYPE(BuiltinConverterGroup, long long);
FCF_CONVERTER_GROUP_APPEND_TYPE(BuiltinConverterGroup, unsigned long long);
FCF_CONVERTER_GROUP_APPEND_TYPE(BuiltinConverterGroup, long int);
FCF_CONVERTER_GROUP_APPEND_TYPE(BuiltinConverterGroup, unsigned long int);
FCF_CONVERTER_GROUP_APPEND_TYPE(BuiltinConverterGroup, float);
FCF_CONVERTER_GROUP_APPEND_TYPE(BuiltinConverterGroup, double);
FCF_CONVERTER_GROUP_APPEND_TYPE(BuiltinConverterGroup, long double);
FCF_CONVERTER_GROUP_APPEND_TYPE(BuiltinConverterGroup, std::string);
FCF_CONVERTER_GROUP_APPEND_TYPE(BuiltinConverterGroup, fcf::Variant);
FCF_CONVERTER_REGISTRATION(BuiltinConverterGroup, BuiltinConverterGroup);

FCF_CONVERTER_GROUP_APPEND_TYPE(IntegerPointerConverterGroup, int*);
FCF_CONVERTER_GROUP_APPEND_TYPE(IntegerPointerConverterGroup, unsigned int*);
FCF_CONVERTER_REGISTRATION(IntegerPointerConverterGroup, IntegerPointerConverterGroup);


FCF_CONVERTER_GROUP_APPEND_TYPE(BoolStringConverterGroup, bool);
FCF_CONVERTER_GROUP_APPEND_TYPE(BoolStringConverterGroup, std::string);
FCF_CONVERTER_REGISTRATION(BoolStringConverterGroup, BoolStringConverterGroup);



#endif // #ifndef _FCF_BASIS__BITS__PART_CONVERT__NDETAILS__REGISTRY_HPP___
