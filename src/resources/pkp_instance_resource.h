// Alvaro Garcia Serrano
#ifndef PKP_INSTANCE_RESOURCE
#define PKP_INSTANCE_RESOURCE

#include "pkp_resource.h"

using namespace godot;

class PKPInstanceResource : public PKPResouce {
    GDCLASS(PKPInstanceResource, PKPResouce);
public:
    int instance_id = -1;

protected:
    static void _bind_methods() {

    }

};

#endif // !PKP_INSTANCE_RESOURCE
