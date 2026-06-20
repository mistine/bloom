/**
 * The BLOOM Project
 * @maintainers mistine, bean07, fsnaix
 * @project_started 5/2/2018
 * @discord https://discord.gg/bloomify
 */

#pragma once
#include "../globals.h"

namespace crypto
{
	namespace helper
	{
		constexpr size_t strlen_c(const char* str)
		{
			return *str ? 1 + strlen_c(str + 1) : 0;
		}
	}

	namespace fnv1
	{
		template <typename Type, Type OffsetBasis, Type Prime>
		struct size_dependant_data
		{
			using type = Type;
			constexpr static auto k_offset_basis = OffsetBasis;
			constexpr static auto k_prime = Prime;
		};

		template <size_t Bits>
		struct size_selector;

		template <>
		struct size_selector<32>
		{
			using type = size_dependant_data<std::uint32_t, 0x811c9dc5ul, 16777619ul>;
		};

		template <>
		struct size_selector<64>
		{
			using type = size_dependant_data<std::uint64_t, 0xcbf29ce484222325ull, 1099511628211ull>;
		};

		// Implements FNV-1a hash algorithm
		template <std::size_t Size>
		class fnv_hash
		{
		private:
			using data_t = typename size_selector<Size>::type;

		public:
			using hash = typename data_t::type;

		private:
			constexpr static auto k_offset_basis = data_t::k_offset_basis;
			constexpr static auto k_prime = data_t::k_prime;

		public:
			template <std::size_t N>
			static __forceinline constexpr auto hash_constexpr(const char(&str)[N], const std::size_t size = N) -> hash
			{
				return static_cast<hash>(1ull * (size == 1
					? (k_offset_basis ^ str[0])
					: (hash_constexpr(str, size - 1) ^ str[size - 1])) * k_prime);
			}

			static auto __forceinline hash_runtime(const char* str) -> hash
			{
				auto result = k_offset_basis;
				do
				{
					result ^= *str++;
					result *= k_prime;
				} while (*(str - 1) != '\0');

				return result;
			}
		};
	}


	namespace PCG // Unfinished
	{
		namespace impl
		{
			constexpr uint64_t pcg32_advance(uint64_t s)
			{
				return s * 6364136223846793005ULL + (1442695040888963407ULL | 1);
			}

			constexpr uint64_t pcg32_advance(uint64_t s, size_t n)
			{
				return n == 0 ? s : pcg32_advance(pcg32_advance(s), n - 1);
			}

			constexpr uint32_t pcg32_xorshift(uint64_t s)
			{
				return ((s >> 18u) ^ s) >> 27u;
			}

			constexpr uint32_t pcg32_rot(uint64_t s)
			{
				return s >> 59u;
			}

			constexpr uint32_t pcg32_output(uint64_t s)
			{
				return (pcg32_xorshift(s) >> pcg32_rot(s)) | (pcg32_xorshift(s) << ((-pcg32_rot(s)) & 31));
			}
		}
	}

	namespace StringCrypt
	{
		namespace impl
		{
			// encrypt/decrypt (it's symmetric, just XORing a random bytestream) a
			// single character of a given string under a seed that is used to advance
			// the rng to that position
			template <uint64_t S>
			constexpr char encrypt_at(const char* s, size_t idx)
			{
				return s[idx] ^ static_cast<char>(PCG::impl::pcg32_output(PCG::impl::pcg32_advance(S, idx + 1)) >> 24);
			}

			// store the string in a char_array for constexpr manipulation
			template <size_t N>
			struct char_array
			{
				char data[N];
			};

			// Encrypt is constexpr where decrypt is not, because encrypt occurs at
			// compile time
			template <uint64_t S, size_t ...Is>
			constexpr char_array<sizeof...(Is)> encrypt(const char* s, std::index_sequence<Is...>)
			{
				return { { encrypt_at<S>(s, Is)... } };
			}

			// Decrypt and encrypt are really the same: just xor the RNG byte stream
			// with the characters. For convenience, decrypt returns a std::string.
			inline std::string decrypt(uint64_t S, const char* s, size_t n)
			{
				std::string ret;
				ret.reserve(n);
				for (size_t i = 0; i < n; ++i)
				{
					S = PCG::impl::pcg32_advance(S);
					ret.push_back(s[i] ^ static_cast<char>(PCG::impl::pcg32_output(S) >> 24));
				}
				return ret;
			}
		}

		template <uint64_t S, size_t N>
		class encrypted_string
		{
		public:
			explicit constexpr encrypted_string(const char(&a)[N])
				: m_enc(impl::encrypt<S>(a, std::make_index_sequence<N - 1>()))
			{
			}

			static constexpr size_t size()
			{
				return N - 1;
			}

			std::string decrypt() const
			{
				return impl::decrypt(S, m_enc.data, N - 1);
			}

		private:
			const impl::char_array<N - 1> m_enc;
		};

		// convenience function for inferring the string size and ensuring no
		// accidental runtime encryption
		template <uint64_t S, size_t N>
		constexpr encrypted_string<S, N> make_encrypted_string(const char(&s)[N])
		{
			return encrypted_string<S, N>(s);
		}
	}
}
using fnv = ::crypto::fnv1::fnv_hash<64>;
#define FNV(str) (std::integral_constant<fnv::hash, fnv::hash_constexpr(str)>::value)
#define FNV_RUNTIME(str) (fnv::hash_runtime(str))

//template<typename T>
//constexpr const char* xor (T str)
//{
//	return Crypto::StringCrypt::make_encrypted_string<std::integral_constant<fnv::hash, fnv::hash_constexpr(__FILE__ __DATE__ __TIME__) + __LINE__>::value>(str).decrypt();
//}
//
//template <typename T>
//constexpr uint64_t operator "" _fnv1(T s, size_t sz)
//{
//	return (std::integral_constant<fnv::hash, fnv::hash_constexpr(s)>::value);
//}
//
//inline uint64_t fnv1(const char* s)
//{
//	return fnv::hash_runtime(s);
//}
//
////constexpr uint64_t operator "" _fnv1(const char* s, size_t)
////{
////	return fnv::hash_runtime(s);
////}
//
//template <std::size_t N>
//const char* operator "" _xor(const char(&s)[N], size_t)
//{
//	uint64_t seed = (std::integral_constant<fnv::hash, fnv::hash_constexpr(__FILE__ __DATE__ __TIME__ __LINE__)>::value);
//	return Crypto::StringCrypt::make_encrypted_string<seed>(s).decrypt();
//}
