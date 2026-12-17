#define DUCKDB_EXTENSION_MAIN

#include "fortune_extension.hpp"
#include "duckdb.hpp"
#include "duckdb/common/exception.hpp"
#include "duckdb/function/scalar_function.hpp"
#include <duckdb/parser/parsed_data/create_scalar_function_info.hpp>

// OpenSSL linked through vcpkg
#include <openssl/opensslv.h>

namespace duckdb {

inline void FortuneScalarFun(DataChunk &args, ExpressionState &state, Vector &result) {
	auto &name_vector = args.data[0];
	UnaryExecutor::Execute<string_t, string_t>(name_vector, result, args.size(), [&](string_t name) {
		return StringVector::AddString(result, "...........🦆 " + name.GetString());
	});
}

inline void FortuneOpenSSLVersionScalarFun(DataChunk &args, ExpressionState &state, Vector &result) {
	auto &name_vector = args.data[0];
	UnaryExecutor::Execute<string_t, string_t>(name_vector, result, args.size(), [&](string_t name) {
		return StringVector::AddString(result, "Fortune " + name.GetString() + ", my linked OpenSSL version is " +
		                                           OPENSSL_VERSION_TEXT);
	});
}

static void LoadInternal(ExtensionLoader &loader) {
	// Register a scalar function
	auto fortune_scalar_function =
	    ScalarFunction("fortune", {LogicalType::VARCHAR}, LogicalType::VARCHAR, FortuneScalarFun);

	loader.RegisterFunction(fortune_scalar_function);

	// Register another scalar function
	auto fortune_openssl_version_scalar_function = ScalarFunction("fortune_openssl_version", {LogicalType::VARCHAR},
	                                                             LogicalType::VARCHAR, FortuneOpenSSLVersionScalarFun);
	loader.RegisterFunction(fortune_openssl_version_scalar_function);
}

void FortuneExtension::Load(ExtensionLoader &loader) {
	LoadInternal(loader);
}
std::string FortuneExtension::Name() {
	return "fortune";
}

std::string FortuneExtension::Version() const {
#ifdef EXT_VERSION_FORTUNE
	return EXT_VERSION_FORTUNE;
#else
	return "";
#endif
}

} // namespace duckdb

extern "C" {

DUCKDB_CPP_EXTENSION_ENTRY(fortune, loader) {
	duckdb::LoadInternal(loader);
}
}
