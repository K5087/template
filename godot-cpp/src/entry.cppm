module;
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/defs.hpp>
export module entry;

import godot;

using namespace godot;

void init_module(ModuleInitializationLevel p_level) {
	if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
		return;
	}

	godot::UtilityFunctions::print("hello,world");
}

void clear_module(ModuleInitializationLevel p_level) {
	if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
		return;
	}
}
export {
	extern "C" {
	// Initialization.
	GDExtensionBool GDE_EXPORT
	init_library(GDExtensionInterfaceGetProcAddress p_get_proc_address,
				 const GDExtensionClassLibraryPtr p_library,
				 GDExtensionInitialization *r_initialization) {

		godot::GDExtensionBinding::InitObject
				init_obj(p_get_proc_address, p_library, r_initialization);

		init_obj.register_initializer(init_module);
		init_obj.register_terminator(clear_module);
		init_obj.set_minimum_library_initialization_level(MODULE_INITIALIZATION_LEVEL_SCENE);

		return init_obj.init();
	}
	}
}
