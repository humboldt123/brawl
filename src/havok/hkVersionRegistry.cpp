#include <havok/hkRegistry.h>
#include <havok/hkStructureLayout.h>

// Index value marking "no predecessor" in the path search.
static int s_nullIndex = -1;

int hkVersionRegistry::Updater::getNumElements(const Updater* const* updaters) {
    int n = 0;
    while (*updaters != 0) {
        n++;
        updaters++;
    }
    return n;
}

hkVersionRegistry::hkVersionRegistry()
    : m_updaters((const Updater**)StaticLinkedUpdaters, Updater::getNumElements(StaticLinkedUpdaters),
                 Updater::getNumElements(StaticLinkedUpdaters)) {
}

hkVersionRegistry::~hkVersionRegistry() {
    for (int it = m_versionToClassNameRegistryMap.getIterator(); m_versionToClassNameRegistryMap.isValid(it);
         it = m_versionToClassNameRegistryMap.getNext(it)) {
        ((hkClassNameRegistry*)m_versionToClassNameRegistryMap.getValue(it))->removeReference();
    }
    m_versionToClassNameRegistryMap.m_impl.clear();
}

// The comparisons go through a bool helper (BYTES: it gives the original's cntlzw tests).
static inline bool versionsEqual(const char* a, const char* b) {
    return hkString::strCmp(a, b) == 0;
}

hkResult hkVersionRegistry::getVersionPath(const char* versionFrom, const char* versionTo,
                                           hkArray<const Updater*>& pathOut) const {
    if (hkString::strCmp(versionFrom, versionTo) == 0) {
        return HK_SUCCESS;
    }

    hkArray<int> prev;
    prev.setSize(m_updaters.getSize(), s_nullIndex);

    hkArray<int> toGoal;   // updaters that do not end at versionTo
    hkArray<int> frontier; // updaters that end at versionTo
    for (int i = 0; i < m_updaters.getSize(); i++) {
        if (versionsEqual(versionTo, m_updaters[i]->m_toVersion)) {
            if (versionsEqual(versionFrom, m_updaters[i]->m_fromVersion)) {
                pathOut.pushBack(m_updaters[i]);
                return HK_SUCCESS;
            }
            frontier.pushBack(i);
        } else {
            toGoal.pushBack(i);
        }
    }

    while (frontier.getSize() != 0) {
        hkArray<int> next;
        for (int a = toGoal.getSize() - 1; a >= 0; a--) {
            int idx = toGoal[a];
            for (int f = 0; f < frontier.getSize(); f++) {
                int fi = frontier[f];
                if (versionsEqual(m_updaters[idx]->m_toVersion, m_updaters[fi]->m_fromVersion)) {
                    prev[idx] = fi;
                    if (versionsEqual(m_updaters[idx]->m_fromVersion, versionFrom)) {
                        for (int cur = idx; cur != -1; cur = prev[cur]) {
                            pathOut.pushBack(m_updaters[cur]);
                        }
                        return HK_SUCCESS;
                    }
                    next.pushBack(idx);
                    toGoal.removeAt(a);
                }
            }
        }
        frontier.swap(next);
    }
    return HK_FAILURE;
}

hkClassNameRegistry* hkVersionRegistry::getClassNameRegistry(const char* versionString) {
    // TODO: clean up (hoisted declarations pick the register numbering; hkStringMap::get spelled out so its
    // temporary is declared before the layout and takes the second stack slot)
    const hkClass* const* classes;
    hkClassNameRegistry* registry;
    const ClassVersion* v;
    hkUlong tmp;
    hkResult res;
    if (m_versionToClassNameRegistryMap.m_impl.get(versionString, &tmp) == HK_SUCCESS) {
        registry = (hkClassNameRegistry*)tmp;
        res = HK_SUCCESS;
    } else {
        res = HK_FAILURE;
    }
    if (res == HK_SUCCESS) {
        return registry;
    }
    v = StaticLinkedClassVersions;
    registry = 0;
    for (; v->m_version != 0; v++) {
        if (hkString::strCmp(versionString, v->m_version) == 0) {
            if (hkString::strCmp(versionString, "Havok-4.0.0-r1") == 0) {
                registry = hkBuiltinTypeRegistry::getInstance().getClassNameRegistry();
                registry->addReference();
            } else {
                registry = new hkClassNameRegistry();
                {
                    classes = v->m_classes;
                    hkStructureLayout layout;
                    hkPointerMapBase<hkUlong> done;
                    for (; *classes != 0; classes++) {
                        layout.computeMemberOffsetsInplace((hkClass*)*classes, done);
                    }
                }
                registry->registerList(v->m_classes);
            }
            m_versionToClassNameRegistryMap.insert(v->m_version, (hkUlong)registry);
            break;
        }
    }
    return registry;
}

hkVersionRegistry* hkVersionRegistry::create() {
    return new hkVersionRegistry();
}

static hkSingletonInitNode hkVersionRegistry_initNode((void* (*)())hkVersionRegistry::create,
                                                      (void**)&hkSingleton<hkVersionRegistry>::s_instance);

template <>
hkVersionRegistry* hkSingleton<hkVersionRegistry>::s_instance = 0;
