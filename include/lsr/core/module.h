#pragma once

#include <map>
#include <iostream>
#include <windows.h>

#include <pugixml/pugixml.hpp>

#include <lsr/util/log.h>
#include <lsr/core/type.h>
#include <lsr/core/macro.h>

NAMESPACE_BEGIN

typedef void* (*LoadFunc)(Props);

/**
 * \brief Resource manager to dynamically load modules.
 * The resource manager caches instantiation handles of 
 * requested modules, and exposes various load() APIs, 
 * which return an instance of the requested module.
 * 
 * How to dynamically load a class from dll 
 * 1. (for each derived class) void __declspec(dllexport) *load_module(params) {return DerivedClass(params)}
 * 2. read derived class name and params
 * 3. handle = LoadLibrary(name.dll)
 * 4. load_module = GetProcAddress(handle, "load_module")
 * 5. (static_cast) base *derived_class = ()load_module(params)
 */
class ModuleManager {
protected:

  // Caches the "load_module()" handles of requested modules
  std::map<std::string, LoadFunc> m_loaded_modules;

  static ModuleManager global_module_manager;

public:

  static ModuleManager* module_manager() {
    return &global_module_manager;
  }

  /**
   * \brief Load a templated module instance from description.
   */
  template <typename T>
  void* load(Props props);// { throw("Not implemented."); }

  /**
   * \brief Load a module instance from description.
   */
  void* load(Props props, const std::string &load_func = "load_module");

  /**
   * \brief Load a module instance warpped within another module.
   * This method tries to load a sub-module, which is explicitly 
   * required in the given module that warps it, i.e.,
   * <warpper_module>
   *   <sub_module></submodule>
   * </warpper_module>
   * This method accepts the warpper module and the name of sub-module to load.
   * It first checks the existence of sub-module name in the warpper description, 
   * then calls load() to load the sub-module instance.
   * If the required sub-module is not provided in the warpper description, 
   * an error is generated.
   */
  void* load(Props props, const char *module_name);
  
  /**
   * \brief Load a module instance warpped within another module.
   * This method tries to load a sub-module, which is not explicitly 
   * required in the given module that warps it, i.e.,
   * <warpper_module>
   *   <sub_module></submodule>
   * </warpper_module>
   * This method accepts the warpper module and the name of sub-module to load.
   * It first checks the existence of sub-module name in the warpper description, 
   * then calls load() to load the sub-module instance.
   * If the required sub-module is not provided in the warpper description, 
   * a sub-module instance with default type is loaded.
   */
  void* load(Props props, const char *module_name, const char *default_type);

};

NAMESPACE_END

// Macro for module instantiation
#define MODULE ModuleManager::module_manager()->load