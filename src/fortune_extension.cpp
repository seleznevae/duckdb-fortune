#define DUCKDB_EXTENSION_MAIN

#include "fortune_extension.hpp"
#include "duckdb.hpp"
#include "duckdb/common/exception.hpp"
#include "duckdb/function/scalar_function.hpp"
#include <duckdb/parser/parsed_data/create_scalar_function_info.hpp>

// OpenSSL linked through vcpkg
#include <openssl/opensslv.h>

namespace duckdb {

namespace {

struct ReadFortuneData : public GlobalTableFunctionState {
	ReadFortuneData() {
	}

	bool called_ {false};
};

static unique_ptr<FunctionData> ReadFortuneBind(ClientContext &context, TableFunctionBindInput &input,
                                                vector<LogicalType> &return_types, vector<Identifier> &names) {
	names.emplace_back("id");
	return_types.emplace_back(LogicalType::BIGINT);

	names.emplace_back("content");
	return_types.emplace_back(LogicalType::VARCHAR);

	return nullptr;
}

unique_ptr<GlobalTableFunctionState> ReadFortuneInit(ClientContext &context, TableFunctionInitInput &input) {
	auto result = make_uniq<ReadFortuneData>();
	return std::move(result);
}

void ReadFortuneFunction(ClientContext &context, TableFunctionInput &data_p, DataChunk &output) {
	auto &data = data_p.global_state->Cast<ReadFortuneData>();
	if (data.called_) {
		// finished returning values
		return;
	}

	data.called_ = true;
	// start returning values
	// either fill up the chunk or return all the remaining columns
	idx_t count = 0;

	// id, VARCHAR
	auto &id = output.data[0];
	// keyword_category, VARCHAR
	auto &content = output.data[1];

	{
		id.Append(Value(0));
		content.Append(Value("foo"));
	}
	{
		id.Append(Value(1));
		content.Append(Value("bar"));
	}
}
} // namespace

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

	// Register a table function.
	TableFunction read_fortune("read_fortune", {LogicalType::VARCHAR}, ReadFortuneFunction, ReadFortuneBind,
	                           ReadFortuneInit);
	loader.RegisterFunction(read_fortune);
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
