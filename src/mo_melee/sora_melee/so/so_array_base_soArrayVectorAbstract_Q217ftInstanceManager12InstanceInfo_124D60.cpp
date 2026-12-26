#pragma force_active off
#include <so/so_array.h>
#include <so/templates/so_array_value_ftInstanceManager_InstanceInfo.h>

template soArrayVectorAbstract<ftInstanceManager::InstanceInfo>::~soArrayVectorAbstract();

// The element's constructor (sora_melee 0x124DA0, empty); the vector constructor in sora_melee passes it to __construct_array.
ftInstanceManager::InstanceInfo::InstanceInfo() { }
