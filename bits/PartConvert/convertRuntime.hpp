#ifndef _FCF_BASIS__BITS__PART_CONVERT__CONVERT_RUNTIME_HPP___
#define _FCF_BASIS__BITS__PART_CONVERT__CONVERT_RUNTIME_HPP___

#include <stdexcept>
#include "ConvertOptions.hpp"
#include "ConvertFunction.hpp"
#include "convertFunctionFunction.hpp"
#include "../../bits/PartType/Type.hpp"
#include "../../bits/PartType/TypeIndexConverter.hpp"
#include "../../bits/PartType/TypeStorage.hpp"

namespace fcf {

  /**
   * @brief Converts data from a generic source to a specific destination type at runtime.
   *
   * @tparam TDestination The target type.
   * @param a_destinationData Pointer to the destination memory.
   * @param a_source Pointer to the source memory.
   * @param a_sourceTypeIndex The TypeIndex of the source data.
   * @param a_options Configuration options for the conversion.
   * @param a_convertFormatIndex The index of the conversion format used to select the converter.
   *                             The format index can be obtained in two ways:
   *                               - by calling the static method fcf::ConvertFormatBasic<TFormat>::index();
   *                               - by passing an instance of the format class directly, since
   *                                 fcf::ConvertFormatBasic<TFormat> defines a conversion operator to FormatIndex
   *                                 (inline operator FormatIndex() const), which returns index().
   *                             Example:
   *                               @code
   *                                 convertFromRuntime<double>(&result, &source, sourceTypeIndex, options, MyConvertFormat::index(), error);
   *                                 // or implicitly through the conversion operator
   *                                 convertFromRuntime<double>(&result, &source, sourceTypeIndex, options, MyConvertFormat(), error);
   *                               @endcode
   *                             For conversions with the default format use fcf::DefaultConvertFormat::index().
   * @param a_error Error handler to capture conversion issues.
   * @note Overloads of this function that do not contain the a_convertFormatIndex parameter
   *       implicitly use fcf::DefaultConvertFormat::index() as the conversion format index.
   */
  template <typename TDestination>
  void convertFromRuntime(TDestination* a_destinationData, const void* a_source, TypeIndex a_sourceTypeIndex, ConvertOptions& a_options, FormatIndex a_convertFormatIndex, Error& a_error) {
    if (std::is_pointer<TDestination>::value && TypeIndexConverter<>::isPointer(a_sourceTypeIndex)) {
      *(int**)a_destinationData = *(int**)a_source;
      return;
    }
    ConvertFunction convFunction = convertFunctionBySourceIndex<TDestination>(a_sourceTypeIndex, a_convertFormatIndex, a_error);
    if (a_error) {
      return;
    }
    convFunction(a_destinationData, a_source, a_options, a_error);
  }

  /**
   * @brief Overload of convertFromRuntime with rvalue error reference.
   */
  template <typename TDestination>
  inline void convertFromRuntime(TDestination* a_destinationData, const void* a_source, TypeIndex a_sourceTypeIndex, ConvertOptions& a_options, FormatIndex a_convertFormatIndex, Error&& a_error = Error{true}) {
    convertFromRuntime(a_destinationData, a_source, a_sourceTypeIndex, a_options, a_convertFormatIndex, a_error);
  }

  /**
   * @brief Overload of convertFromRuntime with rvalue error reference.
   */
  template <typename TDestination>
  inline void convertFromRuntime(TDestination* a_destinationData, const void* a_source, TypeIndex a_sourceTypeIndex, ConvertOptions& a_options, Error& a_error) {
    convertFromRuntime(a_destinationData, a_source, a_sourceTypeIndex, a_options, DefaultConvertFormat::index(), a_error);
  }

  /**
   * @brief Overload of convertFromRuntime with rvalue error reference.
   */
  template <typename TDestination>
  inline void convertFromRuntime(TDestination* a_destinationData, const void* a_source, TypeIndex a_sourceTypeIndex, ConvertOptions& a_options, Error&& a_error = Error{true}) {
    convertFromRuntime(a_destinationData, a_source, a_sourceTypeIndex, a_options, DefaultConvertFormat::index(), a_error);
  }

  /**
   * @brief Overload of convertFromRuntime with rvalue error reference.
   */
  template <typename TDestination>
  inline void convertFromRuntime(TDestination* a_destinationData, const void* a_source, TypeIndex a_sourceTypeIndex, FormatIndex a_formatIndex, Error& a_error) {
    ConvertOptions co;
    convertFromRuntime(a_destinationData, a_source, a_sourceTypeIndex, co, a_formatIndex, a_error);
  }

  /**
   * @brief Overload of convertFromRuntime with rvalue error reference.
   */
  template <typename TDestination>
  inline void convertFromRuntime(TDestination* a_destinationData, const void* a_source, TypeIndex a_sourceTypeIndex, FormatIndex a_formatIndex, Error&& a_error = Error{true}) {
    ConvertOptions co;
    convertFromRuntime(a_destinationData, a_source, a_sourceTypeIndex, co, a_formatIndex, a_error);
  }

  /**
   * @brief Overload of convertFromRuntime with default ConvertOptions.
   */
  template <typename TDestination>
  inline void convertFromRuntime(TDestination* a_destinationData, const void* a_source, TypeIndex a_sourceTypeIndex, Error& a_error) {
    ConvertOptions co;
    convertFromRuntime(a_destinationData, a_source, a_sourceTypeIndex, co, a_error);
  }

  /**
   * @brief Overload of convertFromRuntime with default ConvertOptions and rvalue error reference.
   */
  template <typename TDestination>
  inline void convertFromRuntime(TDestination* a_destinationData, const void* a_source, TypeIndex a_sourceTypeIndex, Error&& a_error = Error{true}) {
    ConvertOptions co;
    convertFromRuntime(a_destinationData, a_source, a_sourceTypeIndex, co, a_error);
  }



  /**
   * @brief Converts data from a specific source type to a generic destination at runtime.
   *
   * @tparam TSource The source type.
   * @param a_destinationData Pointer to the destination memory.
   * @param a_destinationTypeIndex The TypeIndex of the destination data.
   * @param a_source Pointer to the source memory.
   * @param a_options Configuration options for the conversion.
   * @param a_convertFormatIndex The index of the conversion format used to select the converter.
   *                             The format index can be obtained in two ways:
   *                               - by calling the static method fcf::ConvertFormatBasic<TFormat>::index();
   *                               - by passing an instance of the format class directly, since
   *                                 fcf::ConvertFormatBasic<TFormat> defines a conversion operator to FormatIndex
   *                                 (inline operator FormatIndex() const), which returns index().
   *                             Example:
   *                               @code
   *                                 convertToRuntime(&result, resultTypeIndex, &source, options, MyConvertFormat::index(), error);
   *                                 // or implicitly through the conversion operator
   *                                 convertToRuntime(&result, resultTypeIndex, &source, options, MyConvertFormat(), error);
   *                               @endcode
   *                             For conversions with the default format use fcf::DefaultConvertFormat::index().
   * @param a_error Error handler to capture conversion issues.
   * @note Overloads of this function that do not contain the a_convertFormatIndex parameter
   *       implicitly use fcf::DefaultConvertFormat::index() as the conversion format index.
   */
  template <typename TSource>
  void convertToRuntime(void* a_destinationData, TypeIndex a_destinationTypeIndex, const TSource* a_source, ConvertOptions& a_options, FormatIndex a_convertFormatIndex, Error& a_error) {
    if (std::is_pointer<TSource>::value && TypeIndexConverter<>::isPointer(a_destinationTypeIndex)){
      *((int**)a_destinationData) = *(int**)a_source;
      return;
    }
    ConvertFunction convFunction = convertFunctionByDestinationIndex<TSource>(a_destinationTypeIndex, a_convertFormatIndex, a_error);
    convFunction(a_destinationData, a_source, a_options, a_error);
  }

  /**
   * @brief Overload of convertToRuntime with rvalue error reference.
   */
  template <typename TSource>
  inline void convertToRuntime(void* a_destinationData, TypeIndex a_destinationTypeIndex, const TSource* a_source, ConvertOptions& a_options, FormatIndex a_convertFormatIndex, Error&& a_error = Error{true}) {
    convertToRuntime(a_destinationData, a_destinationTypeIndex, a_source, a_options, a_convertFormatIndex, a_error);
  }

  /**
   * @brief Overload of convertToRuntime with the default convert format.
   */
  template <typename TSource>
  inline void convertToRuntime(void* a_destinationData, TypeIndex a_destinationTypeIndex, const TSource* a_source, ConvertOptions& a_options, Error& a_error) {
    convertToRuntime(a_destinationData, a_destinationTypeIndex, a_source, a_options, DefaultConvertFormat::index(), a_error);
  }

  /**
   * @brief Overload of convertToRuntime with the default convert format and rvalue error reference.
   */
  template <typename TSource>
  inline void convertToRuntime(void* a_destinationData, TypeIndex a_destinationTypeIndex, const TSource* a_source, ConvertOptions& a_options, Error&& a_error = Error{true}) {
    convertToRuntime(a_destinationData, a_destinationTypeIndex, a_source, a_options, DefaultConvertFormat::index(), a_error);
  }

  /**
   * @brief Overload of convertToRuntime with default ConvertOptions.
   */
  template <typename TSource>
  inline void convertToRuntime(void* a_destinationData, TypeIndex a_destinationTypeIndex, const TSource* a_source, FormatIndex a_formatIndex, Error& a_error) {
    ConvertOptions co;
    convertToRuntime(a_destinationData, a_destinationTypeIndex, a_source, co, a_formatIndex, a_error);
  }

  /**
   * @brief Overload of convertToRuntime with default ConvertOptions and rvalue error reference.
   */
  template <typename TSource>
  inline void convertToRuntime(void* a_destinationData, TypeIndex a_destinationTypeIndex, const TSource* a_source, FormatIndex a_formatIndex, Error&& a_error = Error{true}) {
    ConvertOptions co;
    convertToRuntime(a_destinationData, a_destinationTypeIndex, a_source, co, a_formatIndex, a_error);
  }

  /**
   * @brief Overload of convertToRuntime with default ConvertOptions and the default convert format.
   */
  template <typename TSource>
  inline void convertToRuntime(void* a_destinationData, TypeIndex a_destinationTypeIndex, const TSource* a_source, Error& a_error) {
    ConvertOptions co;
    convertToRuntime(a_destinationData, a_destinationTypeIndex, a_source, co, a_error);
  }

  /**
   * @brief Overload of convertToRuntime with default ConvertOptions and rvalue error reference.
   */
  template <typename TSource>
  inline void convertToRuntime(void* a_destinationData, TypeIndex a_destinationTypeIndex, const TSource* a_source, Error&& a_error = Error{true}) {
    ConvertOptions co;
    convertToRuntime(a_destinationData, a_destinationTypeIndex, a_source, co, a_error);
  }



  /**
   * @brief Performs a generic runtime conversion between two types identified by their TypeIndex.
   *
   * @param a_resultData Pointer to the destination memory.
   * @param a_resultTypeIndex The TypeIndex of the destination.
   * @param a_sourceData Pointer to the source memory.
   * @param a_sourceTypeIndex The TypeIndex of the source.
   * @param a_options Configuration options for the conversion.
   * @param a_convertFormatIndex The index of the conversion format used to select the converter.
   *                             The format index can be obtained in two ways:
   *                               - by calling the static method fcf::ConvertFormatBasic<TFormat>::index();
   *                               - by passing an instance of the format class directly, since
   *                                 fcf::ConvertFormatBasic<TFormat> defines a conversion operator to FormatIndex
   *                                 (inline operator FormatIndex() const), which returns index().
   *                             Example:
   *                               @code
   *                                 convertRuntime(&result, resultTypeIndex, &source, sourceTypeIndex, options, MyConvertFormat::index(), error);
   *                                 // or implicitly through the conversion operator
   *                                 convertRuntime(&result, resultTypeIndex, &source, sourceTypeIndex, options, MyConvertFormat(), error);
   *                               @endcode
   *                             For conversions with the default format use fcf::DefaultConvertFormat::index().
   * @param a_error Error handler to capture conversion issues.
   * @note Overloads of this function that do not contain the a_convertFormatIndex parameter
   *       implicitly use fcf::DefaultConvertFormat::index() as the conversion format index.
   */
  FCF_BASIS_API void convertRuntime(void* a_resultData, TypeIndex a_resultTypeIndex, const void* a_sourceData, TypeIndex a_sourceTypeIndex, ConvertOptions& a_options, FormatIndex a_convertFormatIndex, Error& a_error);

  /**
   * @brief Inline wrapper for convertRuntime with rvalue error reference.
   */
  inline void convertRuntime(void* a_resultData, TypeIndex a_resultTypeIndex, const void* a_sourceData, TypeIndex a_sourceTypeIndex, ConvertOptions& a_options, FormatIndex a_convertFormatIndex, Error&& a_error = Error{true}) {
    convertRuntime(a_resultData, a_resultTypeIndex, a_sourceData, a_sourceTypeIndex, a_options, a_convertFormatIndex, a_error);
  }

  /**
   * @brief Inline wrapper for convertRuntime with the default convert format.
   */
  inline void convertRuntime(void* a_resultData, TypeIndex a_resultTypeIndex, const void* a_sourceData, TypeIndex a_sourceTypeIndex, ConvertOptions& a_options, Error& a_error) {
    convertRuntime(a_resultData, a_resultTypeIndex, a_sourceData, a_sourceTypeIndex, a_options, DefaultConvertFormat::index(), a_error);
  }

  /**
   * @brief Inline wrapper for convertRuntime with the default convert format and rvalue error reference.
   */
  inline void convertRuntime(void* a_resultData, TypeIndex a_resultTypeIndex, const void* a_sourceData, TypeIndex a_sourceTypeIndex, ConvertOptions& a_options, Error&& a_error = Error{true}) {
    convertRuntime(a_resultData, a_resultTypeIndex, a_sourceData, a_sourceTypeIndex, a_options, DefaultConvertFormat::index(), a_error);
  }

  /**
   * @brief Inline wrapper for convertRuntime with default ConvertOptions.
   */
  inline void convertRuntime(void* a_resultData, TypeIndex a_resultTypeIndex, const void* a_sourceData, TypeIndex a_sourceTypeIndex, FormatIndex a_formatIndex, Error& a_error) {
    ConvertOptions co;
    convertRuntime(a_resultData, a_resultTypeIndex, a_sourceData, a_sourceTypeIndex, co, a_formatIndex, a_error);
  }

  /**
   * @brief Inline wrapper for convertRuntime with default ConvertOptions and rvalue error reference.
   */
  inline void convertRuntime(void* a_resultData, TypeIndex a_resultTypeIndex, const void* a_sourceData, TypeIndex a_sourceTypeIndex, FormatIndex a_formatIndex, Error&& a_error = Error{true}) {
    ConvertOptions co;
    convertRuntime(a_resultData, a_resultTypeIndex, a_sourceData, a_sourceTypeIndex, co, a_formatIndex, a_error);
  }

  /**
   * @brief Inline wrapper for convertRuntime with default ConvertOptions and the default convert format.
   */
  inline void convertRuntime(void* a_resultData, TypeIndex a_resultTypeIndex, const void* a_sourceData, TypeIndex a_sourceTypeIndex, Error& a_error) {
    ConvertOptions co;
    convertRuntime(a_resultData, a_resultTypeIndex, a_sourceData, a_sourceTypeIndex, co, a_error);
  }

  /**
   * @brief Inline wrapper for convertRuntime with default ConvertOptions and rvalue error reference.
   */
  inline void convertRuntime(void* a_resultData, TypeIndex a_resultTypeIndex, const void* a_sourceData, TypeIndex a_sourceTypeIndex, Error&& a_error = Error{true}) {
    ConvertOptions co;
    convertRuntime(a_resultData, a_resultTypeIndex, a_sourceData, a_sourceTypeIndex, co, a_error);
  }


  #ifdef FCF_BASIS_IMPLEMENTATION
    void convertRuntime(void* a_resultData, TypeIndex a_resultTypeIndex, const void* a_sourceData, TypeIndex a_sourceTypeIndex, ConvertOptions& a_options, FormatIndex a_convertFormatIndex, Error& a_error) {
      if (TypeIndexConverter<>::isPointer(a_resultTypeIndex) && TypeIndexConverter<>::isPointer(a_sourceTypeIndex)){
        *((int**)a_resultData) = *(int**)a_sourceData;
        return;
      }
      ConvertFunction convFunction = ::fcf::convertFunction(a_resultTypeIndex, a_sourceTypeIndex, a_convertFormatIndex, a_error);
      if (a_error) {
        return;
      }
      convFunction(a_resultData, a_sourceData, a_options, a_error);
    }
  #endif

} // fcf namespace

#endif // #ifndef _FCF_BASIS__BITS__PART_CONVERT__CONVERT_RUNTIME_HPP___
