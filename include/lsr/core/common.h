#pragma once

#include <assert.h>
#include <memory>
#include <iostream>
#include <windows.h>
#include <filesystem>
#include <lsr/core/macro.h>
#include <lsr/util/log.h>
NAMESPACE_BEGIN
  extern std::filesystem::path xml_path;
  extern Log log_info, log_warn, log_error;
NAMESPACE_END

#include <lsr/core/type.h>
#include <lsr/core/const.h>

#include <lsr/core/bound.h>
#include <lsr/core/module.h>

#include <lsr/math/vector.h>
#include <lsr/math/point.h>
#include <lsr/math/frame.h>
#include <lsr/math/distribution.h>

#include <lsr/core/spectrum.h>
#include <lsr/core/ray.h>

#include <pugixml/pugixml.hpp>