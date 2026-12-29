// Alvaro Garcia Serrano
#ifndef PKP_RESOURCE
#define PKP_RESOURCE

#include <godot_cpp/classes/resource.hpp>

using namespace godot;

class PKPResouce : public Resource {
	GDCLASS(PKPResouce, Resource);
public:
	//Card() {}

	uint32_t pkp_resource_id;
	StringName pkp_resource_name;
	StringName pkp_resource_description;

protected:
	static void _bind_methods() {

	}

};


#endif // !PKP_RESOURCE
