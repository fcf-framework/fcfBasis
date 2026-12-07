#include <iostream>
#include "../../libraries/fcfTest/test.hpp"
#include "../../basis.hpp"

struct ConverterGroupTestInt{
};

FCF_TYPE_REGISTRATION(ConverterGroupTestInt, "ConverterGroupTestInt", 0);

FCF_CONVERTER_GROUP_APPEND_TYPE(ConverterGroupTestInt, int);
FCF_CONVERTER_GROUP_APPEND_TYPE(ConverterGroupTestInt, unsigned int);


struct ConverterGroupTestNumber{
};

FCF_TYPE_REGISTRATION(ConverterGroupTestNumber, "ConverterGroupTestNumber", 0);

FCF_CONVERTER_GROUP_APPEND_TYPE(ConverterGroupTestNumber, ConverterGroupTestInt);
FCF_CONVERTER_GROUP_APPEND_TYPE(ConverterGroupTestNumber, float);
FCF_CONVERTER_GROUP_APPEND_TYPE(ConverterGroupTestNumber, double);


struct ConverterGroupTestIStructFromMode {
  int value;
};

struct ConverterGroupTestIStructToMode {
  int value;
};


FCF_TYPE_REGISTRATION(ConverterGroupTestIStructFromMode, "ConverterGroupTestIStructFromMode", 0);
FCF_TYPE_REGISTRATION(ConverterGroupTestIStructToMode, "ConverterGroupTestIStructToMode", 0);

namespace fcf {
  template <typename Ty>
  class Converter<CL_DIRECT_SOURCE, Ty, ConverterGroupTestIStructFromMode> {
    public:
    void operator()(Ty& a_destination, const ConverterGroupTestIStructFromMode& a_source, ConvertOptions& /*a_options*/, fcf::Error& /*a_error*/) {
      a_destination = a_source.value;
    }
  };
}

FCF_CONVERTER_REGISTRATION_FORCE(ConverterGroupTestInt, ConverterGroupTestIStructFromMode);

namespace fcf {
  template <typename Ty>
  class Converter<CL_DIRECT_DESTINATION, ConverterGroupTestIStructToMode, Ty> {
    public:
    void operator()(ConverterGroupTestIStructToMode& a_destination, const Ty& a_source, ConvertOptions&, fcf::Error&) {
      a_destination.value = a_source;
    }
  };
}

FCF_CONVERTER_REGISTRATION_FORCE(ConverterGroupTestIStructToMode, ConverterGroupTestInt);

FCF_TEST_DECLARE("fcfBasis", "Convert", "converter group"){
  {
    fcf::ConvertFunction convFunc = fcf::convertFunctionByDestinationIndex<ConverterGroupTestIStructFromMode>(fcf::Type<int>().index(), fcf::DefaultConvertFormat().index());
    int dstValue = 0;
    ConverterGroupTestIStructFromMode srcValue{999};
    fcf::ConvertOptions co;
    fcf::Error error(true);
    convFunc(&dstValue, &srcValue, co, error);
    FCF_TEST(dstValue == srcValue.value, dstValue, srcValue.value);
  }
  {
    fcf::ConvertFunction convFunc = fcf::convertFunctionByDestinationIndex<ConverterGroupTestIStructFromMode>(fcf::Type<unsigned int>().index());
    unsigned int dstValue = 0;
    ConverterGroupTestIStructFromMode srcValue{999};
    fcf::ConvertOptions co;
    fcf::Error error(true);
    convFunc(&dstValue, &srcValue, co, error);
    FCF_TEST((int)dstValue == srcValue.value, dstValue, srcValue.value);
  }
  {
    fcf::Error error;
    fcf::ConvertFunction convFunc = fcf::convertFunctionByDestinationIndex<int>(fcf::Type<ConverterGroupTestIStructFromMode>().index(), error);
    FCF_TEST(error);
    FCF_TEST(std::strcmp(error.error,  "FCF_CONVERSION_NOT_FOUND") == 0, error.error);
    FCF_TEST((void*)convFunc == (void*)0)
  }
  {
    fcf::Error error;
    fcf::ConvertFunction convFunc = fcf::convertFunctionByDestinationIndex<unsigned int>(fcf::Type<ConverterGroupTestIStructFromMode>().index(), error);
    FCF_TEST(error);
    FCF_TEST(std::strcmp(error.error,  "FCF_CONVERSION_NOT_FOUND") == 0, error.error);
    FCF_TEST((void*)convFunc == (void*)0)
  }
  {
    fcf::ConvertFunction convFunc = fcf::convertFunctionBySourceIndex<ConverterGroupTestIStructToMode>(fcf::Type<int>().index());
    int srcValue = 999;
    ConverterGroupTestIStructFromMode dstValue{0};
    fcf::ConvertOptions co;
    fcf::Error error(true);
    convFunc(&dstValue, &srcValue, co, error);
    FCF_TEST(dstValue.value == srcValue, dstValue.value, srcValue);
  }
  {
    fcf::ConvertFunction convFunc = fcf::convertFunctionBySourceIndex<ConverterGroupTestIStructToMode>(fcf::Type< unsigned int>().index());
    unsigned int srcValue = 999;
    ConverterGroupTestIStructFromMode dstValue{0};
    fcf::ConvertOptions co;
    fcf::Error error(true);
    convFunc(&dstValue, &srcValue, co, error);
    FCF_TEST(dstValue.value == (int)srcValue, dstValue.value, srcValue);
  }
  {
    fcf::Error error;
    fcf::ConvertFunction convFunc = fcf::convertFunctionBySourceIndex<int>(fcf::Type<ConverterGroupTestIStructToMode>().index(), error);
    FCF_TEST(error);
    FCF_TEST(std::strcmp(error.error,  "FCF_CONVERSION_NOT_FOUND") == 0, error.error);
    FCF_TEST((void*)convFunc == (void*)0)
  }
 


}
