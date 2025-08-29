#pragma once

/* Global macros */

#define NAMESPACE_BEGIN namespace lsr {
#define NAMESPACE_END }


// Macro for module export

// Load a single instance and return a raw pointer to it
#define EXPORT(module) extern "C" { \
  void __declspec(dllexport) *load_module(Props props) { \
    return new module(props); \
  } \
}
// Load a single templated instance and return a raw pointer to it
#define EXPORT_T(module, T) extern "C" { \
  void __declspec(dllexport) *load_module_##T(Props props) { \
    return new module<T>(props); \
  } \
}
// Load with custom factory function
#define EXPORT_V(module) extern "C" { \
  void __declspec(dllexport) *load_module(Props props) { \
    return module(props); \
  } \
}

// Macro for file resolving
#define FILE_RESOLVE(file) (xml_path.parent_path() / file).string()

// Macro for properties setting
#define SET_ATTR(props, name, val) \
  props.append_attribute(name).set_value(val)

#define SET_RGB(props, val) \
  SET_ATTR(props, "r", val[0]); \
  SET_ATTR(props, "g", val[1]); \
  SET_ATTR(props, "b", val[2])

#define SET_RGB_OR_TEXTURE(props, param, param_texname) \
  if (param_texname.empty()) { \
    SET_RGB(props, param); \
  } \
  else { \
    SET_ATTR(props, "type", "bitmap"); \
    SET_ATTR(props, "filepath", param_texname.c_str()); \
  }

#define SET_FLOAT_OR_TEXTURE(props, param, param_texname) \
  if (param_texname.empty()) { \
    SET_ATTR(props, "value", param); \
  } \
  else { \
    SET_ATTR(props, "type", "bitmap"); \
    SET_ATTR(props, "filepath", param_texname.c_str()); \
  }
