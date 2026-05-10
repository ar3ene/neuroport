

#ifndef NLOHMANN_JSON_HPP
#define NLOHMANN_JSON_HPP

#ifndef _MSC_VER
#define NOEXCEPT noexcept
#define NOEXCEPTX noexcept
#define NOEXCEPT_OP noexcept
#else
// MSVC2013 does not support noexcept specifier, nor noexcept operator.
// https://msdn.microsoft.com/en-us/library/wfa0edys.aspx
// It provides related macros _NOEXCEPT, _NOEXCEPT_OP. 
// _NOEXCEPT --> throw()
// _NOEXCEPT_OP is a no-op in MSVC2013.
// _NOEXCEPT isn't compatible with the following construction ctor() noexcept = default. 
// That's why I've defined NOEXCEPTX
#define NOEXCEPT _NOEXCEPT
#define NOEXCEPTX
#define NOEXCEPT_OP(x) _NOEXCEPT_OP(x)
#endif

#include <algorithm>
#include <array>
#include <ciso646>
//@@ - 130, 11 + 147, 24 @@ 
class basic_json
///////////////////////////
// JSON value data types //
///////////////////////////

#ifndef _MSC_VER
/// a type for an object
using object_t = ObjectType<StringType, basic_json>;
/// a type for an array
using array_t = ArrayType<basic_json>;
#else
// MSVC2013 doesn't seem to be able to resolve the varargs template parameters
// json.hpp(152): error C2976: 'std::map' : too few template arguments
//   : see declaration of 'std::map'
// json.hpp(154) : error C2976 : 'std::vector' : too few template arguments
//   : see declaration of 'std::vector'
// The following fully qualified names work:

/// a type for an object
using object_t = ObjectType<StringType, basic_json, std::less<StringType>, AllocatorType<std::pair<const StringType, basic_json> > >;
/// a type for an array
using array_t = ArrayType<basic_json, AllocatorType<basic_json> >;
#endif
/// a type for a string
using string_t = StringType;
/// a type for a boolean
@@ - 185, 13 + 215, 13 @@ class basic_json
number_float_t number_float;

/// default constructor (for null values)
inline json_value() noexcept = default;
inline json_value() NOEXCEPTX = default;
/// constructor for booleans
inline json_value(boolean_t v) noexcept : boolean(v) {}
inline json_value(boolean_t v) NOEXCEPT : boolean(v) {}
/// constructor for numbers (integer)
inline json_value(number_integer_t v) noexcept : number_integer(v) {}
inline json_value(number_integer_t v) NOEXCEPT : number_integer(v) {}
/// constructor for numbers (floating-point)
inline json_value(number_float_t v) noexcept : number_float(v) {}
inline json_value(number_float_t v) NOEXCEPT : number_float(v) {}
/// constructor for empty values of a given type
inline json_value(value_t t)
{
	@@ - 339, 10 + 369, 10 @@ class basic_json
		@brief create a null object(implicitly)
		@ingroup container
		* /
		inline basic_json() noexcept = default;
	inline basic_json() NOEXCEPTX = default;

	/// create a null object (explicitly)
	inline basic_json(std::nullptr_t) noexcept
		inline basic_json(std::nullptr_t) NOEXCEPT
		: basic_json(value_t::null)
	{}

	@@ - 403, 6 + 433, 7 @@ class basic_json
		: basic_json(string_t(value))
	{}

#ifndef _MSC_VER
	/// create a string (implicit)
	template <class V, typename
		std::enable_if<
		@@ - 411, 6 + 442, 12 @@ class basic_json
		inline basic_json(const V& value)
		: basic_json(string_t(value))
	{
	}
#else
	// MSVC2013 fails with:
	// json.hpp(434): error C2794 : 'basic_json' : is not a member of any direct or indirect base class of 'nlohmann::basic_json<std::map,std::vector,std::string,bool,int64_t,double,std::allocator>'
	//    json.hpp(4921) : see reference to class template instantiation 'nlohmann::basic_json<std::map,std::vector,std::string,bool,int64_t,double,std::allocator>' being compiled
	// Not sure how to fix this.
#endif

	/// create a boolean (explicit)
	inline basic_json(boolean_t value)
		@@ - 433, 7 + 470, 7 @@ class basic_json
		std::is_constructible<number_integer_t, T>::value and
		std::numeric_limits<T>::is_integer, T>::type
		= 0>
		inline basic_json(const T value) noexcept
		inline basic_json(const T value) NOEXCEPT
		: basic_json(number_integer_t(value))
	{}

	@@ - 455, 7 + 492, 7 @@ class basic_json
		std::is_constructible<number_float_t, T>::value and
		std::is_floating_point<T>::value > ::type
			 >
			 inline basic_json(const T value) noexcept
			 inline basic_json(const T value) NOEXCEPT
			 : basic_json(number_float_t(value))
	{}

	@@ - 688, 7 + 725, 7 @@ class basic_json
}

/// move constructor
inline basic_json(basic_json&& other) noexcept
inline basic_json(basic_json&& other) NOEXCEPT
: m_type(std::move(other.m_type)),
m_value(std::move(other.m_value))
{
	@@ - 701, 7 + 738, 7 @@ class basic_json
		@brief copy assignment
		@ingroup container
		* /
		inline reference& operator=(basic_json other) noexcept(
		inline reference& operator=(basic_json other) NOEXCEPT_OP(
		std::is_nothrow_move_constructible<value_t>::value and
		std::is_nothrow_move_assignable<value_t>::value and
		std::is_nothrow_move_constructible<json_value>::value and
		@@ - 718, 7 + 755, 7 @@ class basic_json
		@brief destructor
		@ingroup container
		* /
		inline ~basic_json() noexcept
		inline ~basic_json() NOEXCEPT
	{
		switch (m_type) {
			@@ - 777, 7 + 814, 7 @@ class basic_json
				@see https ://docs.python.org/2/library/json.html#json.dump
			*/
				inline string_t dump(const int indent = -1) const noexcept
				inline string_t dump(const int indent = -1) const NOEXCEPT
			{
				if (indent >= 0) {
					@@ - 790, 55 + 827, 55 @@ class basic_json
				}

				/// return the type of the object (explicit)
				inline value_t type() const noexcept
					inline value_t type() const NOEXCEPT
				{
					return m_type;
				}

					// return whether value is null
					inline bool is_null() const noexcept
					inline bool is_null() const NOEXCEPT
				{
					return m_type == value_t::null;
				}

					// return whether value is boolean
					inline bool is_boolean() const noexcept
					inline bool is_boolean() const NOEXCEPT
				{
					return m_type == value_t::boolean;
				}

					// return whether value is number
					inline bool is_number() const noexcept
					inline bool is_number() const NOEXCEPT
				{
					return (m_type == value_t::number_integer) or(m_type == value_t::number_float);
				}

					// return whether value is object
					inline bool is_object() const noexcept
					inline bool is_object() const NOEXCEPT
				{
					return m_type == value_t::object;
				}

					// return whether value is array
					inline bool is_array() const noexcept
					inline bool is_array() const NOEXCEPT
				{
					return m_type == value_t::array;
				}

					// return whether value is string
					inline bool is_string() const noexcept
					inline bool is_string() const NOEXCEPT
				{
					return m_type == value_t::string;
				}

					// return whether value is discarded
					inline bool is_discarded() const noexcept
					inline bool is_discarded() const NOEXCEPT
				{
					return m_type == value_t::discarded;
				}

					/// return the type of the object (implicit)
					inline operator value_t() const noexcept
					inline operator value_t() const NOEXCEPT
				{
					return m_type;
				}
					@@ - 1434, 7 + 1471, 7 @@ class basic_json
					@brief returns an iterator to the first element
					@ingroup container
					* /
					inline iterator begin() noexcept
					inline iterator begin() NOEXCEPT
				{
					iterator result(this);
					result.set_begin();
					@@ - 1445, 7 + 1482, 7 @@ class basic_json
						@brief returns a const iterator to the first element
						@ingroup container
						* /
						inline const_iterator begin() const noexcept
						inline const_iterator begin() const NOEXCEPT
					{
						return cbegin();
					}
						@@ - 1454, 7 + 1491, 7 @@ class basic_json
						@brief returns a const iterator to the first element
						@ingroup container
						* /
						inline const_iterator cbegin() const noexcept
						inline const_iterator cbegin() const NOEXCEPT
					{
						const_iterator result(this);
						result.set_begin();
						@@ - 1465, 7 + 1502, 7 @@ class basic_json
							@brief returns an iterator to one past the last element
							@ingroup container
							* /
							inline iterator end() noexcept
							inline iterator end() NOEXCEPT
						{
							iterator result(this);
							result.set_end();
							@@ - 1476, 7 + 1513, 7 @@ class basic_json
								@brief returns a const iterator to one past the last element
								@ingroup container
								* /
								inline const_iterator end() const noexcept
								inline const_iterator end() const NOEXCEPT
							{
								return cend();
							}
								@@ - 1485, 7 + 1522, 7 @@ class basic_json
								@brief returns a const iterator to one past the last element
								@ingroup container
								* /
								inline const_iterator cend() const noexcept
								inline const_iterator cend() const NOEXCEPT
							{
								const_iterator result(this);
								result.set_end();
								@@ - 1496, 7 + 1533, 7 @@ class basic_json
									@brief returns a reverse iterator to the first element
									@ingroup reversiblecontainer
									* /
									inline reverse_iterator rbegin() noexcept
									inline reverse_iterator rbegin() NOEXCEPT
								{
									return reverse_iterator(end());
								}
									@@ - 1505, 7 + 1542, 7 @@ class basic_json
									@brief returns a const reverse iterator to the first element
									@ingroup reversiblecontainer
									* /
									inline const_reverse_iterator rbegin() const noexcept
									inline const_reverse_iterator rbegin() const NOEXCEPT
								{
									return crbegin();
								}
									@@ - 1514, 7 + 1551, 7 @@ class basic_json
									@brief returns a reverse iterator to one past the last element
									@ingroup reversiblecontainer
									* /
									inline reverse_iterator rend() noexcept
									inline reverse_iterator rend() NOEXCEPT
								{
									return reverse_iterator(begin());
								}
									@@ - 1523, 7 + 1560, 7 @@ class basic_json
									@brief returns a const reverse iterator to one past the last element
									@ingroup reversiblecontainer
									* /
									inline const_reverse_iterator rend() const noexcept
									inline const_reverse_iterator rend() const NOEXCEPT
								{
									return crend();
								}
									@@ - 1532, 7 + 1569, 7 @@ class basic_json
									@brief returns a const reverse iterator to the first element
									@ingroup reversiblecontainer
									* /
									inline const_reverse_iterator crbegin() const noexcept
									inline const_reverse_iterator crbegin() const NOEXCEPT
								{
									return const_reverse_iterator(cend());
								}
									@@ - 1541, 7 + 1578, 7 @@ class basic_json
									@brief returns a const reverse iterator to one past the last element
									@ingroup reversiblecontainer
									* /
									inline const_reverse_iterator crend() const noexcept
									inline const_reverse_iterator crend() const NOEXCEPT
								{
									return const_reverse_iterator(cbegin());
								}
									@@ - 1555, 7 + 1592, 7 @@ class basic_json
									@brief checks whether the container is empty
									@ingroup container
									* /
									inline bool empty() const noexcept
									inline bool empty() const NOEXCEPT
								{
									switch (m_type) {
										@@ - 1586, 7 + 1623, 7 @@ class basic_json
											@brief returns the number of elements
											@ingroup container
											* /
											inline size_type size() const noexcept
											inline size_type size() const NOEXCEPT
										{
											switch (m_type) {
												@@ - 1617, 7 + 1654, 7 @@ class basic_json
													@brief returns the maximum possible number of elements
													@ingroup container
													* /
													inline size_type max_size() const noexcept
													inline size_type max_size() const NOEXCEPT
												{
													switch (m_type) {
														@@ - 1650, 7 + 1687, 7 @@ class basic_json
															///////////////

															/// clears the contents
															inline void clear() noexcept
															inline void clear() NOEXCEPT
														{
															switch (m_type) {
																@@ - 1785, 7 + 1822, 7 @@ class basic_json
																	@brief exchanges the values
																	@ingroup container
																	* /
																	inline void swap(reference other) noexcept(
																	inline void swap(reference other) NOEXCEPT_OP(
																	std::is_nothrow_move_constructible<value_t>::value and
																	std::is_nothrow_move_assignable<value_t>::value and
																	std::is_nothrow_move_constructible<json_value>::value and
																	@@ - 1844, 7 + 1881, 7 @@ class basic_json
																	@brief comparison : equal
																	@ingroup container
																	* /
																	friend bool operator==(const_reference lhs, const_reference rhs) noexcept
																	friend bool operator==(const_reference lhs, const_reference rhs) NOEXCEPT
																{
																	const auto lhs_type = lhs.type();
																	const auto rhs_type = rhs.type();
																	@@ - 1888, 13 + 1925, 13 @@ class basic_json
																		@brief comparison : not equal
																		@ingroup container
																		* /
																		friend bool operator!=(const_reference lhs, const_reference rhs) noexcept
																		friend bool operator!=(const_reference lhs, const_reference rhs) NOEXCEPT
																	{
																		return not(lhs == rhs);
																	}

																		/// comparison: less than
																		friend bool operator<(const_reference lhs, const_reference rhs) noexcept
																		friend bool operator<(const_reference lhs, const_reference rhs) NOEXCEPT
																	{
																		const auto lhs_type = lhs.type();
																		const auto rhs_type = rhs.type();
																		@@ - 1938, 19 + 1975, 19 @@ class basic_json
																	}

																	/// comparison: less than or equal
																	friend bool operator<=(const_reference lhs, const_reference rhs) noexcept
																	friend bool operator<=(const_reference lhs, const_reference rhs) NOEXCEPT
																		{
																			return not(rhs < lhs);
																		}

																			/// comparison: greater than
																			friend bool operator>(const_reference lhs, const_reference rhs) noexcept
																			friend bool operator>(const_reference lhs, const_reference rhs) NOEXCEPT
																		{
																			return not(lhs <= rhs);
																		}

																			/// comparison: greater than or equal
																			friend bool operator>=(const_reference lhs, const_reference rhs) noexcept
																			friend bool operator>=(const_reference lhs, const_reference rhs) NOEXCEPT
																		{
																			return not(lhs < rhs);
																		}
																			@@ - 2018, 7 + 2055, 7 @@ class basic_json
																			///////////////////////////

																			/// return the type as string
																			inline string_t type_name() const noexcept
																			inline string_t type_name() const NOEXCEPT
																		{
																			switch (m_type) {
																				@@ - 2070, 7 + 2107, 7 @@ class basic_json
																					@param s  the string to escape
																					@return escaped string
																					* /
																					static string_t escape_string(const string_t& s) noexcept
																					static string_t escape_string(const string_t& s) NOEXCEPT
																				{
																					// create a result string of at least the size than s
																					string_t result;
																					@@ - 2171, 7 + 2208, 7 @@ class basic_json
																						@param currentIndent  the current indent level(only used internally)
																						* /
																						inline string_t dump(const bool prettyPrint, const unsigned int indentStep,
																						const unsigned int currentIndent = 0) const noexcept
																						const unsigned int currentIndent = 0) const NOEXCEPT
																					{
																						// variable to hold indentation for recursive calls
																						auto new_indent = currentIndent;
																						@@ - 2274, 9 + 2311, 17 @@ class basic_json
																						{
																							// 15 digits of precision allows round-trip IEEE 754
																							// string->double->string
#ifndef _MSC_VER
																							const auto sz = static_cast<unsigned int>(std::snprintf(nullptr, 0, "%.15g", m_value.number_float));
																							std::vector<typename string_t::value_type> buf(sz + 1);
																							std::snprintf(&buf[0], buf.size(), "%.15g", m_value.number_float);
#else
																							// MSVC2013 doesn't have std::snprintf (a C99 function)
																							// no idea if _snprintf is a valid substitute for std::snprintf
																							const auto sz = static_cast<unsigned int>(_snprintf(nullptr, 0, "%.15g", m_value.number_float));
																							std::vector<typename string_t::value_type> buf(sz + 1);
																							_snprintf(&buf[0], buf.size(), "%.15g", m_value.number_float);
#endif
																							return string_t(buf.data());
																						}

																						@@ - 2317, 13 + 2362, 21 @@ class basic_json
																							///////////////

																							/// an iterator value
																						union internal_iterator
#ifndef _MSC_VER
																						union
#else
																							// MSVC doesn't support unrestricted unions.
																							// http://stackoverflow.com/questions/30417121/is-it-legal-to-store-an-stl-iterator-inside-a-union/30417415#30417415
																							// This could be worked-around using placement new into buffer.
																						struct // HACK
#endif
																							internal_iterator
																						{
																							/// iterator for JSON objects
																							typename object_t::iterator object_iterator;
																							/// iterator for JSON arrays
																							typename array_t::iterator array_iterator;
																							/// generic iteraotr for all other value types
																							/// generic iterator for all other value types
																							difference_type generic_iterator;

																							/// default constructor
																							@@ - 2339, 21 + 2392, 21 @@ class basic_json

																						public:
																							/// the type of the values when the iterator is dereferenced
																							using value_type = basic_json::value_type;
																							using value_type = typename basic_json::value_type;
																							/// a type to represent differences between iterators
																							using difference_type = basic_json::difference_type;
																							using difference_type = typename basic_json::difference_type;
																							/// defines a pointer to the type iterated over (value_type)
																							using pointer = basic_json::pointer;
																							using pointer = typename basic_json::pointer;
																							/// defines a reference to the type iterated over (value_type)
																							using reference = basic_json::reference;
																							using reference = typename basic_json::reference;
																							/// the category of the iterator
																							using iterator_category = std::bidirectional_iterator_tag;
																							using iterator_category = typename std::bidirectional_iterator_tag;

																							/// default constructor
																							inline iterator() = default;

																							/// constructor for a given JSON instance
																							inline iterator(pointer object) noexcept : m_object(object)
																								inline iterator(pointer object) NOEXCEPT : m_object(object)
																							{
																								switch (m_object->m_type) {
																									@@ - 2376, 12 + 2429, 12 @@ class basic_json
																								}

																								/// copy constructor
																								inline iterator(const iterator& other) noexcept
																									inline iterator(const iterator& other) NOEXCEPT
																									: m_object(other.m_object), m_it(other.m_it)
																								{}

																								/// copy assignment
																								inline iterator& operator=(iterator other) noexcept(
																									inline iterator& operator=(iterator other) NOEXCEPT_OP(
																									std::is_nothrow_move_constructible<pointer>::value and
																									std::is_nothrow_move_assignable<pointer>::value and
																									std::is_nothrow_move_constructible<internal_iterator>::value and
																									@@ - 2395, 7 + 2448, 7 @@ class basic_json

																							private:
																								/// set the iterator to the first value
																								inline void set_begin() noexcept
																									inline void set_begin() NOEXCEPT
																								{
																									switch (m_object->m_type) {
																										@@ - 2427, 7 + 2480, 7 @@ class basic_json
																									}

																									/// set the iterator past the last value
																									inline void set_end() noexcept
																										inline void set_end() NOEXCEPT
																									{
																										switch (m_object->m_type) {
																											@@ - 2855, 21 + 2908, 21 @@ class basic_json

																										public:
																											/// the type of the values when the iterator is dereferenced
																											using value_type = basic_json::value_type;
																											using value_type = typename basic_json::value_type;
																											/// a type to represent differences between iterators
																											using difference_type = basic_json::difference_type;
																											using difference_type = typename basic_json::difference_type;
																											/// defines a pointer to the type iterated over (value_type)
																											using pointer = basic_json::const_pointer;
																											using pointer = typename basic_json::const_pointer;
																											/// defines a reference to the type iterated over (value_type)
																											using reference = basic_json::const_reference;
																											using reference = typename basic_json::const_reference;
																											/// the category of the iterator
																											using iterator_category = std::bidirectional_iterator_tag;
																											using iterator_category = typename std::bidirectional_iterator_tag;

																											/// default constructor
																											inline const_iterator() = default;

																											/// constructor for a given JSON instance
																											inline const_iterator(pointer object) noexcept : m_object(object)
																												inline const_iterator(pointer object) NOEXCEPT : m_object(object)
																											{
																												switch (m_object->m_type) {
																													@@ - 2892, 7 + 2945, 7 @@ class basic_json
																												}

																												/// copy constructor given a nonconst iterator
																												inline const_iterator(const iterator& other) noexcept : m_object(other.m_object)
																													inline const_iterator(const iterator& other) NOEXCEPT : m_object(other.m_object)
																												{
																													switch (m_object->m_type) {
																														@@ - 2917, 12 + 2970, 12 @@ class basic_json
																													}

																													/// copy constructor
																													inline const_iterator(const const_iterator& other) noexcept
																														inline const_iterator(const const_iterator& other) NOEXCEPT
																														: m_object(other.m_object), m_it(other.m_it)
																													{}

																													/// copy assignment
																													inline const_iterator& operator=(const_iterator other) noexcept(
																														inline const_iterator& operator=(const_iterator other) NOEXCEPT_OP(
																														std::is_nothrow_move_constructible<pointer>::value and
																														std::is_nothrow_move_assignable<pointer>::value and
																														std::is_nothrow_move_constructible<internal_iterator>::value and
																														@@ - 2936, 7 + 2989, 7 @@ class basic_json

																												private:
																													/// set the iterator to the first value
																													inline void set_begin() noexcept
																														inline void set_begin() NOEXCEPT
																													{
																														switch (m_object->m_type) {
																															@@ - 2968, 7 + 3021, 7 @@ class basic_json
																														}

																														/// set the iterator past the last value
																														inline void set_end() noexcept
																															inline void set_end() NOEXCEPT
																														{
																															switch (m_object->m_type) {
																																@@ - 3383, 10 + 3436, 10 @@ class basic_json
																															};

																															/// a reverse random access iterator for the basic_json class
																															class reverse_iterator : private std::reverse_iterator<basic_json::iterator>
																																class reverse_iterator : private std::reverse_iterator<typename basic_json::iterator>
																																{
																																public:
																																	inline reverse_iterator(const typename std::reverse_iterator<basic_json::iterator>::iterator_type&
																																							inline reverse_iterator(const typename std::reverse_iterator<typename basic_json::iterator>::iterator_type&
																																							it)
																																							: std::reverse_iterator<basic_json::iterator>(it) {}

																																	@@ - 3404, 11 + 3457, 11 @@ class basic_json
																																};

																																/// a const reverse random access iterator for the basic_json class
																																class const_reverse_iterator : private std::reverse_iterator<basic_json::const_iterator>
																																	class const_reverse_iterator : private std::reverse_iterator<typename basic_json::const_iterator>
																																	{
																																	public:
																																		inline const_reverse_iterator(const typename
																																									  std::reverse_iterator<basic_json::const_iterator>::iterator_type& it)
																																									  std::reverse_iterator<typename basic_json::const_iterator>::iterator_type& it)
																																									  : std::reverse_iterator<basic_json::const_iterator>(it) {}

																																		/// return the key of an object iterator
																																		@@ - 3463, 14 + 3516, 14 @@ class basic_json
																																			using lexer_char_t = unsigned char;

																																		/// constructor with a given buffer
																																		inline lexer(const string_t& s) noexcept
																																			inline lexer(const string_t& s) NOEXCEPT
																																			: m_stream(nullptr), m_buffer(s)
																																		{
																																			m_content = reinterpret_cast<const lexer_char_t*>(s.c_str());
																																			m_start = m_cursor = m_content;
																																			m_limit = m_content + s.size();
																																		}
																																		inline lexer(std::istream* s) noexcept
																																			inline lexer(std::istream* s) NOEXCEPT
																																			: m_stream(s)
																																		{
																																			getline(*m_stream, m_buffer);
																																			@@ - 3555, 7 + 3608, 7 @@ class basic_json
																																		}

																																		/// return name of values of type token_type
																																		inline static std::string token_type_name(token_type t) noexcept
																																			inline static std::string token_type_name(token_type t) NOEXCEPT
																																		{
																																			switch (t) {
																																				@@ - 3600, 7 + 3653, 7 @@ class basic_json
																																					@return the class of the next token read from the buffer
																																					* /
																																					inline token_type scan() noexcept
																																					inline token_type scan() NOEXCEPT
																																				{
																																					// pointer for backtracking information
																																					m_marker = nullptr;
																																					@@ - 4365, 7 + 4418, 7 @@ class basic_json
																																				}

																																				/// append data from the stream to the internal buffer
																																				inline void yyfill() noexcept
																																				inline void yyfill() NOEXCEPT
																																					{
																																						if (not m_stream or not * m_stream) {
																																							@@ - 4389, 7 + 4442, 7 @@ class basic_json
																																						}

																																						/// return string representation of last read token
																																						inline string_t get_token() const noexcept
																																							inline string_t get_token() const NOEXCEPT
																																						{
																																							return string_t(reinterpret_cast<typename string_t::const_pointer>(m_start),
																																							static_cast<size_t>(m_cursor - m_start));
																																							@@ - 4870, 7 + 4923, 7 @@ namespace std
																																								* /
																																								template <>
																																							inline void swap(nlohmann::json& j1,
																																											 nlohmann::json& j2) noexcept(
																																											 nlohmann::json& j2) NOEXCEPT_OP(
																																											 is_nothrow_move_constructible<nlohmann::json>::value and
																																											 is_nothrow_move_assignable<nlohmann::json>::value
																																											 )
																																											 @@ - 4900, 10 + 4953, 15 @@ no parse error occurred.
																																											 @param s  a string representation of a JSON object
																																											 @return a JSON object
																																											 * /
#ifndef _MSC_VER
																																											 inline nlohmann::json operator "" _json(const char* s, std::size_t)
																																							{
																																								return nlohmann::json::parse(reinterpret_cast<nlohmann::json::string_t::value_type*>
																																															 (const_cast<char*>(s)));
																																							}
#else
																																											 // User defined string literals not available in MSVC2013:
																																											 // http://stackoverflow.com/questions/23207825/c-11-user-defined-literals-with-microsoft-visual-studio-2013
#endif

#endif