#include <iostream>
#include "../../libraries/fcfTest/test.hpp"
#include "../../basis.hpp"

struct ConverterNestedGroupTestInt{};
FCF_TYPE_REGISTRATION(ConverterNestedGroupTestInt, "ConverterNestedGroupTestInt", 0);
FCF_CONVERTER_GROUP_APPEND_TYPE(ConverterNestedGroupTestInt, int);
FCF_CONVERTER_GROUP_APPEND_TYPE(ConverterNestedGroupTestInt, unsigned int);


struct ConverterNestedGroupTestNumber{};
FCF_TYPE_REGISTRATION(ConverterNestedGroupTestNumber, "ConverterNestedGroupTestNumber", 0);
FCF_CONVERTER_GROUP_APPEND_TYPE(ConverterNestedGroupTestNumber, ConverterNestedGroupTestInt);
FCF_CONVERTER_GROUP_APPEND_TYPE(ConverterNestedGroupTestNumber, float);
FCF_CONVERTER_GROUP_APPEND_TYPE(ConverterNestedGroupTestNumber, double);


struct ConverterNestedGroupTestStruct {
  int value;
};
FCF_TYPE_REGISTRATION(ConverterNestedGroupTestStruct, "ConverterNestedGroupTestStruct", 0);

namespace fcf {
  template <typename Ty>
  class Converter<CL_DIRECT_SOURCE, Ty, ConverterNestedGroupTestStruct> {
    public:
    void operator()(Ty& a_destination, const ConverterNestedGroupTestStruct& a_source, ConvertOptions& /*a_options*/, fcf::Error& /*a_error*/) {
      a_destination = (Ty)a_source.value;
    }
  };

  template <typename Ty>
  class Converter<CL_DIRECT_DESTINATION, ConverterNestedGroupTestStruct, Ty> {
    public:
    void operator()(ConverterNestedGroupTestStruct& a_destination, const Ty& a_source, ConvertOptions& /*a_options*/, fcf::Error& /*a_error*/) {
      a_destination.value = (int)a_source;
    }
  };
}


FCF_CONVERTER_REGISTRATION_FORCE(ConverterNestedGroupTestNumber, ConverterNestedGroupTestStruct);
FCF_CONVERTER_REGISTRATION_FORCE(ConverterNestedGroupTestStruct, ConverterNestedGroupTestNumber);


template <typename Ty>
void converterNestedGroupTest() {
  {
    typedef Ty CurentType;
    CurentType dstValue = 0;
    ConverterNestedGroupTestStruct srcValue{999};
    fcf::convertRuntime(&dstValue, fcf::Type<CurentType>().index(), &srcValue, fcf::Type<ConverterNestedGroupTestStruct>().index());
    FCF_TEST(dstValue == 999, dstValue);
    FCF_TEST(dstValue == (Ty)srcValue.value, dstValue, srcValue.value);
  }
  {
    typedef Ty CurentType;
    ConverterNestedGroupTestStruct dstValue{0};
    CurentType srcValue{999};
    fcf::convertRuntime(&dstValue, fcf::Type<ConverterNestedGroupTestStruct>().index(), &srcValue, fcf::Type<CurentType>().index());
    FCF_TEST(dstValue.value == 999, dstValue.value);
    FCF_TEST((Ty)dstValue.value == srcValue, dstValue.value, srcValue);
  }
}

FCF_TEST_DECLARE("fcfBasis", "Convert", "converter nested group"){
  {
    fcf::ConvertFunction convFunc = fcf::convertFunctionByDestinationIndex<ConverterNestedGroupTestStruct>(fcf::Type<float>().index());
    float dstValue = 0;
    ConverterNestedGroupTestStruct srcValue{999};
    fcf::ConvertOptions co;
    fcf::Error error(true);
    convFunc(&dstValue, &srcValue, co, error);
    FCF_TEST(dstValue == srcValue.value, dstValue, srcValue.value);
  }
  converterNestedGroupTest<int>();
  converterNestedGroupTest<unsigned int>();
  converterNestedGroupTest<float>();
  converterNestedGroupTest<double>();
}
