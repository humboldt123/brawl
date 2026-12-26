#define SO_SOUND_3D_GENERATOR_ACCESSER_FULL
#include <mt/mt_vector.h>
#include <so/sound/so_sound_3d_generator_accesser_impl.h>
#include <so/sound/so_sound_manager.h>
#include <types.h>

void soSound3dGeneratorAccesser::GeneratorInstance::initialize() {
    m_id = -1;
    m_soundGenerator = NULL;
}

void soSound3dGeneratorAccesser::allocateInstance(GeneratorInstance* inst, const Vec3f* pos) {
    if (inst->m_id == -1) {
        int id = g_soSoundManager.allocateGenerator();
        if (id != -1) {
            inst->m_soundGenerator = g_soSoundManager.getGenerator(id);
            inst->m_id = id;
            Vec3f p = *pos;
            inst->m_soundGenerator->setPos(&p);
        }
    }
}

void soSound3dGeneratorAccesser::freeInstance(GeneratorInstance* inst) {
    if (inst->m_id != -1) {
        g_soSoundManager.freeGenerator(inst->m_id);
        inst->initialize();
    }
}

soSound3dGeneratorAccesserImpl::soSound3dGeneratorAccesserImpl() {
    m_generatorInstance.initialize();
}

// BYTES: the position is not written through (the original's parameter may be a const pointer, which our shared header
// does not declare).
void soSound3dGeneratorAccesserImpl::activate(Vec3f* __restrict pos) {
    allocateInstance(&m_generatorInstance, pos);
}

void soSound3dGeneratorAccesserImpl::deactivate() {
    freeInstance(&m_generatorInstance);
}

soSound3dGeneratorAccesser::GeneratorInstance* soSound3dGeneratorAccesserImpl::getInstance(int) {
    return &m_generatorInstance;
}

soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }



