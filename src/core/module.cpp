#include <lsr/core/module.h>
#include <lsr/core/common.h>

NAMESPACE_BEGIN
  ModuleManager ModuleManager::global_module_manager;

#define load_(T) \
template <> \
void* ModuleManager::load<T>(Props props) { \
  return load(props, std::string("load_module_"#T)); \
}

load_(Spectrum)
load_(Float)

void* ModuleManager::load(Props props, const std::string &load_func) {

  if (props.empty())
    log_error << "Cannot load from empty property. " 
      << "The required (sub-)module is not properly specified.";
  
  const std::string type = props.attribute("type").value();
  
  if (type.empty())
    log_error << "Module '" << props.name() << "' does not have a type specification.";

  // Load library if requested module type is not cached
  if (m_loaded_modules.find(type) == m_loaded_modules.end()) {
    
    // Load module library (DLL).
    // For simplicity, the library resource is released when the main
    // process terminates, thus no explicit call to FreeLibrary(handle).
    auto handle = LoadLibrary(("module/" + type + ".dll").c_str());
    if (handle == nullptr)
      log_error << "Module '" << props.name() << "(" 
        << type << ")' does not have an implementation.";
    
    auto func = (LoadFunc)GetProcAddress(handle, load_func.c_str());
    if (func == nullptr)
      log_error << "Module '" << props.name() << "(" 
        << type << ")' does not have a load_module() implementation.";
    
    m_loaded_modules[type] = func;
  }
  return m_loaded_modules[type](props);
}

void* ModuleManager::load(Props props, const char *module_name) {
  
  auto sub_props = props.child(module_name);
  
  // Error if the required sub-module is not provided
  if (sub_props.empty()) {

    if (*(props.name()) == '\0')
      log_error << "Requires module '" << module_name << "' explicitly.";
    else
      log_error << "Module '" << props.name() << "(" << props.attribute("type").value() 
        << ")' explicitly requires sub-module '" << module_name << "', which is not provided.";
  }
  
  return load(sub_props);
}

void* ModuleManager::load(Props props, const char *module_name, const char *default_type) {

  auto sub_props = props.child(module_name);
  
  // Alert and use default if the required sub-module is not provided
  if (sub_props.empty()) {

    std::ostringstream s;

    if (*(props.name()) == '\0')
      s << "Requires ";
    else
      s << "Module '" << props.name() << '(' 
        << props.attribute("type").value() << ")' requires ";
    
    log_warn << s.str() << "sub-module '" << module_name << "', "
      << "which is not provided. The default " 
      << module_name << " '" << default_type << "' is used.";
    
    // Set sub-module with default type
    sub_props = props.append_child(module_name);
    SET_ATTR(sub_props, "type", default_type);
  }

  return load(sub_props);
}

NAMESPACE_END