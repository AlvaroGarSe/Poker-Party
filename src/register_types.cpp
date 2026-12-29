#include "register_types.h"

#include "systems/pkp_game_controller.h"
#include "resources/pkp_resource.h"
#include "resources/pkp_poker_card.h"

#include <gdextension_interface.h>
#include <godot_cpp/core/defs.hpp>
#include <godot_cpp/godot.hpp>

using namespace godot;

void initialize_pokerparty_module(ModuleInitializationLevel p_level) {
	if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
		return;
	}

	//GDREGISTER_CLASS(Card);
	GDREGISTER_CLASS(GameController);
	GDREGISTER_CLASS(PKPResouce);
	GDREGISTER_CLASS(PKPInstanceResource);
	GDREGISTER_CLASS(PokerCard);
	GDREGISTER_CLASS(GameState);
	GDREGISTER_CLASS(PlayerState);
}

void uninitialize_pokerparty_module(ModuleInitializationLevel p_level) {
	if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
		return;
	}
}

extern "C" {
	// Initialization.
	GDExtensionBool GDE_EXPORT poker_party_init(GDExtensionInterfaceGetProcAddress p_get_proc_address, const GDExtensionClassLibraryPtr p_library, GDExtensionInitialization* r_initialization) {
		godot::GDExtensionBinding::InitObject init_obj(p_get_proc_address, p_library, r_initialization);

		init_obj.register_initializer(initialize_pokerparty_module);
		init_obj.register_terminator(uninitialize_pokerparty_module);
		init_obj.set_minimum_library_initialization_level(MODULE_INITIALIZATION_LEVEL_SCENE);

		return init_obj.init();
	}
}