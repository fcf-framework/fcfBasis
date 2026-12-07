#ifndef _FCF_BASIS__BITS__PART_TYPE__TYPE_DEFINITION_HPP___
#define _FCF_BASIS__BITS__PART_TYPE__TYPE_DEFINITION_HPP___

#include <list>
#include <set>
#include <vector>
#include <type_traits>

#include "TypePredecl.hpp"

#include "../../bits/PartType/TypeStorageDecl.hpp"
#include "../../bits/PartConvert/ConverterRegistrationDecl.hpp"
#include "../../bits/PartTypes/UniversalCall.hpp"
#include "../../bits/PartType/TypeId.hpp"
#include "../../bits/PartSpecifier/NDetails/SpecifierRefRegistrarDecl.hpp"

namespace fcf{

  /**
   * @brief Primary template for the Type structure.
   *
   * @tparam Ty The type being described.
   * @tparam TInfoMode The mode determining how type information is handled.
   */
  template <typename Ty, typename TInfoMode>
  struct Type;

  template <typename Ty, typename = void>
  struct TypeTrialInitializer;

  /**
   * @brief Specialization of the Type structure for the Nop mode.
   *
   * This is the standard implementation used for most registered types.
   * It provides access to type metadata, converters, and specifiers.
   */
  template <typename Ty>
  struct Type<Ty, Nop> {

      template <typename, typename>
      friend struct TypeTrialInitializer;

      template <typename TContainer, typename TSubSpecifier>
      friend class SpecifierRegistrar;

      template <typename, typename, typename>
      friend struct NDetails::SpecifierRefRegistrarImpl;

      template <typename, typename, typename, typename>
      friend struct NDetails::SpecifierRegistrarIfTypeDeclaredImpl;

      template <typename TDestination, typename TSource, typename TFormat>
      friend void converterRegistration();

      /** @brief The underlying type owned by this Type descriptor. */
      typedef Ty         owner_type;

      /**
       * @brief Default constructor.
       *
       * Initializes the type information in the global type storage if not already present.
       */
      Type();

      /**
       * @brief Returns the human-readable name of the type.
       * @return A constant reference to the type name string.
       */
      inline const std::string& name();

      /**
       * @brief Returns the unique index of the type.
       * @return The unsigned integer index representing this type.
       */
      inline TypeIndex index();

      /**
       * @brief Returns the size of the data for the type.
       * @return Type size in bytes
       */
      inline size_t size();

      /**
       * @brief Retrieves the TypeInfo structure for this type.
       * @return A pointer to the constant TypeInfo object.
       */
      inline const TypeInfo* typeInfo();

      /**
       * @brief Returns the map of specifiers registered for this type.
       * @return A constant reference to the map of specifier information.
       */
      inline const TypeInfo::SpecifiersType& specifiers();

      /**
       * @brief Retrieves a specifier universal call for a given specifier type.
       *
       * If the specifier is not found, throw fcf::SpecifierNotFoundException.
       *
       * @tparam TSpecifier The type of the specifier to retrieve.
       * @return A UniversalCall function pointer.
       */
      template <typename TSubSpecifier>
      inline UniversalCall specifierUniversalCall() const;

      /**
       * @brief Retrieves a specifier universal call for a given specifier type.
       *
       * @tparam TSpecifier The type of the specifier to retrieve.
       * @param fcf::Exception* a_dstError - Pointer to an error object whose fields 
       *                                     will be filled in case of failure. May be zero.
       * @return A UniversalCall function pointer. If the specifier is not found, a null pointer is returned.
       */
      template <typename TSubSpecifier>
      inline UniversalCall specifierUniversalCall(fcf::Exception* a_dstError) const;

      /**
       * @brief Retrieves a specifier call for a given specifier type.
       *
       * If the specifier is not found, throw fcf::SpecifierNotFoundException.
       * 
       * @tparam TSpecifier The type of the specifier to retrieve.
       * @return A TSpecifier::CallType function pointer.
       */
      template <typename TSpecifier>
      inline typename TSpecifier::CallType specifierCall() const;

      /**
       * @brief Retrieves a specifier call for a given specifier type.
       *
       * @tparam TSpecifier The type of the specifier to retrieve.
       * @param fcf::Exception* a_dstError - Pointer to an error object whose fields 
       *                                     will be filled in case of failure. May be zero.
       * @return A TSpecifier::CallType function pointer. If the specifier is not found, a null pointer is returned.
       */
      template <typename TSpecifier>
      inline typename TSpecifier::CallType specifierCall(fcf::Exception* a_dstError) const;

      /**
       * @brief Returns the map of converters for this type.
       * @return A constant reference to the map of converters.
       */
      inline const TypeInfo::ConvertersType& converters();

      /**
       * @brief Returns the map of back-converters for this type.
       * @return A constant reference to the map of back-converters.
       */
      inline const TypeInfo::ConvertersType& backConverters();

    protected:
      static void _classInitialize();

      /** @brief Static pointer to the type's metadata in the global storage. */
      static TypeInfo* _info;
  };

} // fcf namespace

#endif // #ifndef _FCF_BASIS__BITS__PART_TYPE__TYPE_DEFINITION_HPP___
