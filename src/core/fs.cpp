#include <filesystem>
#include <lsr/util/log.h>

NAMESPACE_BEGIN

std::filesystem::path xml_path;

Log log_info("INFO", std::cout);
Log log_warn("WARNING", std::cout);
Log log_error("ERROR", std::cout);

NAMESPACE_END