#ifndef _FCF_BASIS__BITS__PART_CONVERT__CONVERT_HPP___
#define _FCF_BASIS__BITS__PART_CONVERT__CONVERT_HPP___

#include "ConvertOptions.hpp"
#include "ConvertSelector.hpp"
#include "ConvertFormat.hpp"


namespace fcf {

  /**
   * @brief Converts a source value to a new destination value.
   *
   * @tparam TResult The target type.
   * @tparam TSource The source type.
   * @tparam TFormat The conversion format used for selecting the converter (DefaultConvertFormat by default).
   * @param a_source The source value.
   * @param a_error Error handler to capture conversion issues.
   * @return The converted value of type TResult.
   */
  template <typename TResult, typename TSource, typename TFormat = DefaultConvertFormat>
  TResult convert(const TSource& a_source, Error& a_error) {
    TResult result;
    ConvertOptions co;
    ConvertSelector<TResult, TSource, TFormat>()(result, a_source, co, a_error);
    return result;
  }

  /**
   * @brief Overload of convert that returns a new value with rvalue error.
   */
  template <typename TResult, typename TSource, typename TFormat = DefaultConvertFormat>
  inline TResult convert(const TSource& a_source, Error&& a_error = Error{true}) {
    return convert<TResult, TSource, TFormat>(a_source, a_error);
  }



  /**
   * @brief Converts a source value to a new destination value using specific options.
   *
   * @tparam TResult The target type.
   * @tparam TSource The source type.
   * @tparam TFormat The conversion format used for selecting the converter (DefaultConvertFormat by default).
   * @param a_source The source value.
   * @param a_options Configuration options for the conversion.
   * @param a_error Error handler to capture conversion issues.
   * @return The converted value of type TResult.
   */
  template <typename TResult, typename TSource, typename TFormat = DefaultConvertFormat>
  TResult convert(const TSource& a_source, ConvertOptions& a_options, Error& a_error) {
    TResult result;
    ConvertSelector<TResult, TSource, TFormat>()(result, a_source, a_options, a_error);
    return result;
  }

  /**
   * @brief Overload of convert that returns a new value with options and rvalue error.
   */
  template <typename TResult, typename TSource, typename TFormat = DefaultConvertFormat>
  inline TResult convert(const TSource& a_source, ConvertOptions& a_options, Error&& a_error = Error{true}) {
    return convert<TResult, TSource, TFormat>(a_source, a_options, a_error);
  }



  /**
   * @brief Converts a source value into an existing destination object.
   *
   * @tparam TDest The target type.
   * @tparam TSource The source type.
   * @tparam TFormat The conversion format used for selecting the converter (DefaultConvertFormat by default).
   * @param a_dst The destination object to be updated.
   * @param a_source The source value.
   * @param a_options Configuration options for the conversion.
   * @param a_error Error handler to capture conversion issues.
   */
  template <typename TDest, typename TSource, typename TFormat = DefaultConvertFormat>
  void convert(TDest& a_dst, const TSource& a_source, ConvertOptions& a_options, Error& a_error) {
    ConvertSelector<TDest, TSource, TFormat>()(a_dst, a_source, a_options, a_error);
  }

  /**
   * @brief Overload of convert into existing destination with rvalue error.
   */
  template <typename TDest, typename TSource, typename TFormat = DefaultConvertFormat>
  inline void convert(TDest& a_dst, const TSource& a_source, ConvertOptions& a_options, Error&& a_error = Error{true}) {
    convert<TDest, TSource, TFormat>(a_dst, a_source, a_options, a_error);
  }



  /**
   * @brief Converts a source value into an existing destination object using default options.
   *
   * @tparam TDest The target type.
   * @tparam TSource The source type.
   * @tparam TFormat The conversion format used for selecting the converter (DefaultConvertFormat by default).
   * @param a_dst The destination object to be updated.
   * @param a_source The source value.
   * @param a_error Error handler to capture conversion issues.
   */
  template <typename TDest, typename TSource, typename TFormat = DefaultConvertFormat>
  void convert(TDest& a_dst, const TSource& a_source, Error& a_error) {
    ConvertOptions co;
    ConvertSelector<TDest, TSource, TFormat>()(a_dst, a_source, co, a_error);
  }

  /**
   * @brief Overload of convert into existing destination with default options and rvalue error.
   */
  template <typename TDest, typename TSource, typename TFormat = DefaultConvertFormat>
  inline void convert(TDest& a_dst, const TSource& a_source, Error&& a_error = Error{true}) {
    return convert<TDest, TSource, TFormat>(a_dst, a_source, a_error);
  }

} // fcf namespace

#endif // #ifndef _FCF_BASIS__BITS__PART_CONVERT__CONVERT_HPP___
