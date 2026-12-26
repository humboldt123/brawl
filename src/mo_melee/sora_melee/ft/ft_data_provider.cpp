#include <ft/ft_common_data_accesser.h>
#include <ft/ft_info.h>
#include <ai/ai_mgr.h>
#include <ft/ft_manager.h>
#include <ft/ft_slot_manager.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_memory_pool.h>
#include <revolution/OS/OSError.h>
#include <so/so_common_data_accesser.h>
#include <stdio.h>
#include <string.h>
#include <it/it_manager.h>
#include <snd/snd_system.h>
#include <so/so_archive_db.h>
#include <types.h>
#include <ut/ut_list.h>
#include <gf/gf_module.h>

extern "C" {
    s32 fn_27_70004(void* arg0);
    sndSystem* fn_27_141840();      // sndSystem::getInstance (the map name)
    ftSlotManager* fn_27_144124();  // ftSlotManager::getInstance (the map name)
    // ftSlotManager::onLoaded (the map name); defined in ft_slot.cpp under this stand-in name.
    void fn_27_1220DC(ftSlotManager* slotManager, int index, int p3, int resourceType, int kind, u32 p5, u32 resourceId);
    void fn_27_1455FC(int kind, void* data); // ftCommonDataAccesser::setupDat (the map name)

    extern const int lbl_27_rodata_1C60[];
    extern const int lbl_27_rodata_1D3C[];
} // extern "C"

extern int g_ftItemEnabled;

namespace {
enum { Fighter_Num = 55 };
const u32 SoundGroup_None = 0xFFFFFFFF;

// The .pac of each fighter kind below /fighter/.
const char* const s_fighterPaths[Fighter_Num] = {
    "mario/FitMario.pac",
    "donkey/FitDonkey.pac",
    "link/FitLink.pac",
    "samus/FitSamus.pac",
    "yoshi/FitYoshi.pac",
    "kirby/FitKirby.pac",
    "fox/FitFox.pac",
    "pikachu/FitPikachu.pac",
    "luigi/FitLuigi.pac",
    "captain/FitCaptain.pac",
    "ness/FitNess.pac",
    "koopa/FitKoopa.pac",
    "peach/FitPeach.pac",
    "zelda/FitZelda.pac",
    "sheik/FitSheik.pac",
    "popo/FitPopo.pac",
    NULL,
    "marth/FitMarth.pac",
    "gamewatch/FitGameWatch.pac",
    "falco/FitFalco.pac",
    "ganon/FitGanon.pac",
    "wario/FitWario.pac",
    "metaknight/FitMetaknight.pac",
    "pit/FitPit.pac",
    "szerosuit/FitSZerosuit.pac",
    "pikmin/FitPikmin.pac",
    "lucas/FitLucas.pac",
    "diddy/FitDiddy.pac",
    "poketrainer/FitPokeTrainer.pac",
    "pokelizardon/FitPokeLizardon.pac",
    "pokezenigame/FitPokeZenigame.pac",
    "pokefushigisou/FitPokeFushigisou.pac",
    "dedede/FitDedede.pac",
    "lucario/FitLucario.pac",
    "ike/FitIke.pac",
    "robot/FitRobot.pac",
    NULL,
    "purin/FitPurin.pac",
    NULL,
    NULL,
    NULL,
    "toonlink/FitToonLink.pac",
    NULL,
    NULL,
    "wolf/FitWolf.pac",
    NULL,
    "snake/FitSnake.pac",
    "sonic/FitSonic.pac",
    "gkoopa/FitGKoopa.pac",
    "warioman/FitWarioMan.pac",
    "zakoboy/FitZakoBoy.pac",
    "zakogirl/FitZakoGirl.pac",
    "zakochild/FitZakoChild.pac",
    "zakoball/FitZakoBall.pac",
    "mario/FitMario.pac",
};
// The .pac of the hat Kirby wears after he copies the kind.
const char* const s_kirbyPaths[Fighter_Num] = {
    "kirby/FitKirbyMario.pac",
    "kirby/FitKirbyDonkey.pac",
    "kirby/FitKirbyLink.pac",
    "kirby/FitKirbySamus.pac",
    "kirby/FitKirbyYoshi.pac",
    NULL,
    "kirby/FitKirbyFox.pac",
    "kirby/FitKirbyPikachu.pac",
    "kirby/FitKirbyLuigi.pac",
    "kirby/FitKirbyCaptain.pac",
    "kirby/FitKirbyNess.pac",
    "kirby/FitKirbyKoopa.pac",
    "kirby/FitKirbyPeach.pac",
    "kirby/FitKirbyZelda.pac",
    "kirby/FitKirbySheik.pac",
    "kirby/FitKirbyPopo.pac",
    NULL,
    "kirby/FitKirbyMarth.pac",
    "kirby/FitKirbyGameWatch.pac",
    "kirby/FitKirbyFalco.pac",
    "kirby/FitKirbyGanon.pac",
    "kirby/FitKirbyWario.pac",
    "kirby/FitKirbyMetaknight.pac",
    "kirby/FitKirbyPit.pac",
    "kirby/FitKirbySZerosuit.pac",
    "kirby/FitKirbyPikmin.pac",
    "kirby/FitKirbyLucas.pac",
    "kirby/FitKirbyDiddy.pac",
    NULL,
    "kirby/FitKirbyPokeLizardon.pac",
    "kirby/FitKirbyPokeZenigame.pac",
    "kirby/FitKirbyPokeFushigisou.pac",
    "kirby/FitKirbyDedede.pac",
    "kirby/FitKirbyLucario.pac",
    "kirby/FitKirbyIke.pac",
    "kirby/FitKirbyRobot.pac",
    NULL,
    "kirby/FitKirbyPurin.pac",
    NULL,
    NULL,
    NULL,
    "kirby/FitKirbyToonLink.pac",
    NULL,
    NULL,
    "kirby/FitKirbyWolf.pac",
    NULL,
    "kirby/FitKirbySnake.pac",
    "kirby/FitKirbySonic.pac",
    NULL,
    "kirby/FitKirbyWario.pac",
    NULL,
    NULL,
    NULL,
    NULL,
    "kirby/FitKirbyMario.pac",
};
// How the Kirby hat models are filed: 0 = none, 1 = one per costume, 2 = one for all.
const u8 s_kirbyModelTypes[Fighter_Num] = {
    2, 1, 2, 2, 2, 0, 2, 2, 2, 2, 2,
    2, 2, 2, 2, 2, 0, 2, 2, 1, 2, 2,
    2, 2, 2, 1, 2, 2, 0, 2, 2, 2, 2,
    2, 2, 2, 0, 1, 0, 0, 0, 2, 0, 0,
    2, 0, 1, 2, 2, 2, 0, 0, 0, 0, 2,
};
// The entry model: 0 = none, 1 = one for all costumes, 2 = one per costume.
const u8 s_entryTypes[Fighter_Num] = {
    1, 1, 0, 1, 0, 1, 1, 1, 1, 1, 0,
    0, 2, 0, 0, 1, 0, 0, 1, 1, 0, 1,
    1, 0, 0, 1, 1, 1, 0, 0, 0, 0, 1,
    0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0,
    1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1,
};
// The result screen data: 0 = none, 1 = one for all costumes, 2 = one per costume.
const u8 s_resultTypes[Fighter_Num] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
    1, 0, 0, 1, 1, 1, 0, 0, 0, 0, 1,
    0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0,
    0, 0, 1, 1, 0, 1, 0, 0, 0, 0, 1,
};
// The module of each fighter kind.
const char* const s_moduleNames[Fighter_Num] = {
    "ft_mario.rel",
    "ft_donkey.rel",
    "ft_link.rel",
    "ft_samus.rel",
    "ft_yoshi.rel",
    "ft_kirby.rel",
    "ft_fox.rel",
    "ft_pikachu.rel",
    "ft_luigi.rel",
    "ft_captain.rel",
    "ft_ness.rel",
    "ft_koopa.rel",
    "ft_peach.rel",
    "ft_zelda.rel",
    "ft_zelda.rel",
    "ft_iceclimber.rel",
    NULL,
    "ft_marth.rel",
    "ft_gamewatch.rel",
    "ft_falco.rel",
    "ft_ganon.rel",
    "ft_wario.rel",
    "ft_metaknight.rel",
    "ft_pit.rel",
    "ft_samus.rel",
    "ft_pikmin.rel",
    "ft_lucas.rel",
    "ft_diddy.rel",
    NULL,
    "ft_poke.rel",
    "ft_poke.rel",
    "ft_poke.rel",
    "ft_dedede.rel",
    "ft_lucario.rel",
    "ft_ike.rel",
    "ft_robot.rel",
    NULL,
    "ft_purin.rel",
    NULL,
    NULL,
    NULL,
    "ft_toonlink.rel",
    NULL,
    NULL,
    "ft_wolf.rel",
    NULL,
    "ft_snake.rel",
    "ft_sonic.rel",
    "ft_koopa.rel",
    "ft_wario.rel",
    "ft_zako.rel",
    "ft_zako.rel",
    "ft_zako.rel",
    "ft_zako.rel",
    "ft_mario.rel",
};
// The costumes of each kind that have a model of their own; the others show costume 00.
const u16 s_costumeMasks[Fighter_Num] = {
    0x107D, 0x103F, 0x107B, 0x303F, 0x107B, 0x103F, 0x103F, 0x100F, 0x107F, 0x103F, 0x107D,
    0x307B, 0x303F, 0x103F, 0x103F, 0x103F, 0x103F, 0x103F, 0x1002, 0x103F, 0x103F, 0x1FFF,
    0x103F, 0x103F, 0x103F, 0x103F, 0x103F, 0x307D, 0x101F, 0x101F, 0x101F, 0x101F, 0x107D,
    0x1077, 0x103F, 0x107D, 0x0000, 0x101F, 0x0000, 0x0000, 0x0000, 0x107B, 0x0000, 0x0000,
    0x103F, 0x0000, 0x103F, 0x1037, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
};

const char* const s_commonPath = "/fighter/Fighter.pac";
const char* const s_pacSuffix = ".pac";
const char* const s_pcsSuffix = ".pcs"; // the compressed file
const char* const s_darkSuffix = "Dark";
const char* const s_fakeSuffix = "Fake";
const char* const s_spySuffix = "Spy";
const char* const s_finalSuffix = "Final";
const char* const s_motionSuffix = "Motion";
const char* const s_etcSuffix = "Etc";
const char* const s_motionEtcSuffix = "MotionEtc";
const char* const s_entrySuffix = "Entry";
const char* const s_resultSuffix = "Result";

// The costume numbers with files of their own, and the bit that marks the see-through (Spy) variant.
enum {
    Costume_Dark = 12,
    Costume_Fake = 13,
    Costume_Mask = 0xF,
    Costume_Spy = 0x80,
};

char s_pathFormat[] = "/fighter/%s%s%s";

// "/fighter/<path without .pac><suffix><.pac or .pcs>". HYPOTHESIS: the name; req inlines it everywhere.
static void makePath(char* out, const char* path, const char* suffix, bool isCompressed) {
    char name[128];
    strcpy(name, path);
    size_t length = strlen(name);
    name[length - strlen(s_pacSuffix)] = '\0';
    if (isCompressed == true) {
        sprintf(out, s_pathFormat, name, suffix, s_pcsSuffix);
    } else {
        sprintf(out, s_pathFormat, name, suffix, s_pacSuffix);
    }
}
}

ftDataProvider::ftDataTaskResource::~ftDataTaskResource() {
}

ftDataProvider::ftDataTask::~ftDataTask() {
}

utRef::~utRef() {
}

ftDataProvider::~ftDataProvider() {
    if (removeResourceTask(&m_commonTask, true) == true) {
        if (m_commonSoundGroup >= 0) {
            g_sndSystem->freeGroup(m_commonSoundGroup, 0);
            m_commonSoundGroup = -1;
        }
    }
    ftCommonDataAccesser::reset();
    soArchiveDb::release(0);
    g_ftDataProvider = NULL;
}

ftDataProvider::ftDataTaskResource* ftDataProvider::searchTask(ftKind kind, int p2, int p3, int p4, u32 p5) {
    ftDataTaskResource* task = searchList(&m_activeTaskList, kind, p2, p3, p4, p5);
    if (task == NULL) {
        task = searchList(&m_compTaskList, kind, p2, p3, p4, p5);
    }
    return task;
}

int ftInfo::getSoundGroupId(int kind) {
    return lbl_27_rodata_1C60[kind];
}

int ftInfo::getKirbySoundGroupId(int kind) {
    return lbl_27_rodata_1D3C[kind];
}

void ftDataProvider::reqItem(ftKind kind) {
    if (ftCommonDataAccesser::isValidDat(kind) == true) {
        ftData* data = g_ftCommonDataAccesser.getData(kind);
        if (data->unk60 != NULL) {
            for (int i = 0; i < data->unk60->m_count; i++) {
                if (g_ftItemEnabled != 0) {
                    if (!itManager::getInstance()->isCompItemKindArchive(data->unk60->m_items[i], 0, true)) {
                        itManager::getInstance()->preloadItemKindArchive(data->unk60->m_items[i], 0, itArchive::Temp, true);
                    }
                }
            }
        }
    }
}

extern const u8 lbl_27_rodata_1E18[]; // flags of each fighter kind; bit 1 = has a final smash file, bit 4 = has a MotionEtc file

bool ftDataProvider::req(ftKind kind, int p2, int p3, int resourceType, u8 p5, srHeapType heap, bool p7, bool p8) {
    // MATCH-ONLY: the (0, ...) around the first free task of five cases gives the pointer the register of the original.
    ftDataTaskResource* newTask;
    switch (resourceType) {
    case Resource_Module: {
        const char* moduleName = s_moduleNames[kind];
        if (moduleName == NULL) {
            return false;
        }
        ftDataTaskResource* task = searchTaskAnyModel(kind, resourceType, p5);
        if (task != NULL) {
            task->m_ref.m_count++;
        } else {
            // HYPOTHESIS: p7 is a heap here, although the mangled name says bool.
            g_gfModuleManager->setTempolaryLoadHeap(static_cast<HeapType>(p7));
            OSReport("#load fighter overlay kind:%d heap:%d \n", kind, heap);
            gfModuleManager::LoadRequestResult result;
            gfModuleManager::loadModuleRequest(&result, g_gfModuleManager, moduleName, heap, true, false);
            ftDataTaskResource* freeTask = (0, static_cast<ftDataTaskResource*>(m_freeTaskList.getNode(0U)));
            freeTask->init(NULL, kind, 0xFF, resourceType, 0xFF, 0xFF, p8, heap, 3, -1, false);
            m_freeTaskList.remove(freeTask);
            m_compTaskList.addTail(freeTask);
        }
        break;
    }
    case Resource_Fighter: {
        ftDataTaskResource* task = searchTaskAnyModel(kind, resourceType, p5);
        if (task != NULL) {
            task->m_ref.m_count++;
        } else {
            ftDataTaskResource* freeTask = (0, static_cast<ftDataTaskResource*>(m_freeTaskList.getNode(0U)));
            char path[64];
            if (kind == 0x36) {
                sprintf(path, "/fighter/mariod/FitMarioD.pac");
            } else {
                sprintf(path, "/fighter/%s", s_fighterPaths[kind]);
            }
            freeTask->init(path, kind, 0xFF, resourceType, 0xFF, 0xFF, p8, heap, 3, -1, false);
            m_freeTaskList.remove(freeTask);
            m_activeTaskList.addTail(freeTask);
        }
        break;
    }
    case Resource_PokeTrainerEffect: {
        switch (kind) {
        case Fighter_PokeTrainer:
        case Fighter_PokeLizardon:
        case Fighter_PokeZenigame:
        case Fighter_PokeFushigisou: {
            ftDataTaskResource* task = searchTaskAnyModel(kind, resourceType, p5);
            if (task != NULL) {
                task->m_ref.m_count++;
            } else {
                ftDataTaskResource* freeTask = (0, static_cast<ftDataTaskResource*>(m_freeTaskList.getNode(0U)));
                freeTask->init("/fighter/poketrainer/FitPokeTrainerEff.pac", -1, 0xFF, resourceType, 0xFF, 0xFF, p8, Heaps::FighterEffect, 3, -1, false);
                m_freeTaskList.remove(freeTask);
                m_activeTaskList.addTail(freeTask);
            }
            break;
        }
        default:
            return false;
        }
        break;
    }
    case Resource_PokeTrainerSound:
    case Resource_Sound: {
        if (lbl_27_rodata_1C60[kind] == SoundGroup_None) {
            return false;
        }
        ftDataTaskResource* task = searchTaskAnyModel(kind, resourceType, p5);
        if (task != NULL) {
            task->m_ref.m_count++;
        } else {
            int soundKind = kind;
            int heapLevel = 3;
            if (resourceType == Resource_PokeTrainerSound) {
                soundKind = Fighter_PokeTrainer;
            }
            if (soundKind == Fighter_PokeTrainer) {
                heapLevel = 7;
            }
            int handle = g_sndSystem->loadSoundGroup(static_cast<SndGroupID>(lbl_27_rodata_1C60[soundKind]), heapLevel, true);
            OSReport("load fighter sound kind:%d ret:%x\n", soundKind, handle);
            ftDataTaskResource* freeTask = (0, static_cast<ftDataTaskResource*>(m_freeTaskList.getNode(0U)));
            freeTask->init(NULL, kind, 0xFF, resourceType, 0xFF, 0xFF, p8, heap, 3, handle, false);
            m_freeTaskList.remove(freeTask);
            m_compTaskList.addTail(freeTask);
        }
        break;
    }
    case Resource_Model: {
        newTask = static_cast<ftDataTaskResource*>(m_freeTaskList.getNode(0U));
        bool isCompressed = false;
        if (m_isUseCompressedMode == true && g_HeapInfos[Heaps::FighterTechqniq].m_name != NULL && kind != Fighter_Koopa && kind != 0x30) {
            isCompressed = true;
        }
        char path[64];
        if (p5 & Costume_Spy) {
            if (kind == Fighter_Purin || kind == Fighter_Sonic || kind == Fighter_Pikachu) {
                char suffix[16];
                if (s_costumeMasks[kind] & (1 << (p5 & Costume_Mask))) {
                    sprintf(suffix, "Spy%02d", p5 & Costume_Mask);
                } else {
                    strcpy(suffix, "Spy00");
                }
                makePath(path, s_fighterPaths[kind], suffix, isCompressed);
            } else if (kind == Fighter_Wario) {
                char suffix[16];
                if (static_cast<int>(p5 & Costume_Mask) < 6) {
                    strcpy(suffix, "Spy00");
                } else {
                    strcpy(suffix, "Spy01");
                }
                makePath(path, s_fighterPaths[kind], suffix, isCompressed);
            } else {
                makePath(path, s_fighterPaths[kind], s_spySuffix, isCompressed);
            }
        } else if (kind == 0x30 || kind == 0x31) {
            makePath(path, s_fighterPaths[kind], "00", isCompressed);
        } else if (kind == Fighter_GameWatch) {
            if (p5 == Costume_Dark) {
                makePath(path, s_fighterPaths[kind], s_darkSuffix, isCompressed);
            } else {
                makePath(path, s_fighterPaths[kind], "00", isCompressed);
            }
        } else if (p5 == Costume_Dark) {
            makePath(path, s_fighterPaths[kind], s_darkSuffix, isCompressed);
        } else if (p5 == Costume_Fake) {
            makePath(path, s_fighterPaths[kind], s_fakeSuffix, isCompressed);
        } else {
            char suffix[16];
            if (s_costumeMasks[kind] & (1 << p5)) {
                sprintf(suffix, "%02d", p5 & Costume_Mask);
            } else {
                strcpy(suffix, "00");
            }
            makePath(path, s_fighterPaths[kind], suffix, isCompressed);
        }
        newTask->init(path, kind, p5, resourceType, p2, 0xFF, p8, heap, 3, -1, isCompressed);
        m_freeTaskList.remove(newTask);
        m_activeTaskList.addTail(newTask);
        break;
    }
    case Resource_Motion: {
        if (lbl_27_rodata_1E18[kind] & 0x10) {
            return false;
        }
        newTask = static_cast<ftDataTaskResource*>(m_freeTaskList.getNode(0U));
        char path[64];
        if (kind == 0x31) {
            makePath(path, s_fighterPaths[Fighter_Wario], s_motionSuffix, false);
        } else {
            makePath(path, s_fighterPaths[kind], s_motionSuffix, false);
        }
        newTask->init(path, kind, 0xFF, resourceType, p2, 0xFF, p8, heap, 3, -1, false);
        m_freeTaskList.remove(newTask);
        m_activeTaskList.addTail(newTask);
        break;
    }
    case Resource_Etc: {
        if (lbl_27_rodata_1E18[kind] & 0x10) {
            return false;
        }
        newTask = static_cast<ftDataTaskResource*>(m_freeTaskList.getNode(0U));
        char path[64];
        makePath(path, s_fighterPaths[kind], s_etcSuffix, false);
        newTask->init(path, kind, 0xFF, resourceType, p2, 0xFF, p8, heap, 3, -1, false);
        m_freeTaskList.remove(newTask);
        m_activeTaskList.addTail(newTask);
        break;
    }
    case Resource_MotionEtc: {
        if (!(lbl_27_rodata_1E18[kind] & 0x10)) {
            return false;
        }
        newTask = static_cast<ftDataTaskResource*>(m_freeTaskList.getNode(0U));
        char path[64];
        makePath(path, s_fighterPaths[kind], s_motionEtcSuffix, false);
        newTask->init(path, kind, 0xFF, resourceType, p2, 0xFF, p8, heap, 3, -1, false);
        m_freeTaskList.remove(newTask);
        m_activeTaskList.addTail(newTask);
        break;
    }
    case Resource_Final: {
        if (!(lbl_27_rodata_1E18[kind] & 2)) {
            return false;
        }
        newTask = static_cast<ftDataTaskResource*>(m_freeTaskList.getNode(0U));
        char path[64];
        if ((p5 & Costume_Spy) &&
            (kind == Fighter_PokeTrainer || kind == Fighter_Sonic || kind == Fighter_Fox || kind == Fighter_Falco ||
             kind == Fighter_Wolf || kind == Fighter_Captain || kind == Fighter_Ganon)) {
            if (kind == Fighter_Falco) {
                makePath(path, s_fighterPaths[Fighter_Fox], "FinalSpy", false);
            } else {
                makePath(path, s_fighterPaths[kind], "FinalSpy", false);
            }
        } else if (kind == Fighter_PokeTrainer) {
            char suffix[16];
            if (s_costumeMasks[kind] & (1 << (p5 & Costume_Mask))) {
                sprintf(suffix, "%s%02d", s_finalSuffix, p5 & Costume_Mask);
            } else {
                sprintf(suffix, "%s00", s_finalSuffix);
            }
            makePath(path, s_fighterPaths[kind], suffix, false);
        } else if (kind == Fighter_Falco) {
            makePath(path, s_fighterPaths[Fighter_Fox], s_finalSuffix, false);
        } else {
            makePath(path, s_fighterPaths[kind], s_finalSuffix, false);
        }
        newTask->init(path, kind, 0xFF, resourceType, p2, 0xFF, false, Heaps::FighterTechqniq, 3, -1, false);
        m_freeTaskList.remove(newTask);
        m_activeTaskList.addTail(newTask);
        break;
    }
    case Resource_Entry: {
        if (s_entryTypes[kind] == 0) {
            return false;
        }
        ftDataTaskResource* task = searchTaskAnyModel(kind, resourceType, p5);
        if (task != NULL) {
            task->m_ref.m_count++;
        } else {
            newTask = static_cast<ftDataTaskResource*>(m_freeTaskList.getNode(0U));
            char path[64];
            if (s_entryTypes[kind] == 2) {
                char suffix[16];
                if (s_costumeMasks[kind] & (1 << (p5 & Costume_Mask))) {
                    sprintf(suffix, "%s%02d", s_entrySuffix, p5 & Costume_Mask);
                } else {
                    sprintf(suffix, "%s00", s_entrySuffix);
                }
                makePath(path, s_fighterPaths[kind], suffix, false);
                newTask->init(path, kind, p5, resourceType, 0xFF, 0xFF, false, Heaps::FighterTechqniq, 3, -1, false);
            } else {
                makePath(path, s_fighterPaths[kind], s_entrySuffix, false);
                newTask->init(path, kind, 0xFF, resourceType, 0xFF, 0xFF, false, Heaps::FighterTechqniq, 3, -1, false);
            }
            m_freeTaskList.remove(newTask);
            m_activeTaskList.addTail(newTask);
        }
        break;
    }
    case Resource_Result: {
        if (s_resultTypes[kind] == 0) {
            return false;
        }
        ftDataTaskResource* task = searchTaskAnyModel(kind, resourceType, p5);
        if (task != NULL) {
            task->m_ref.m_count++;
        } else {
            newTask = static_cast<ftDataTaskResource*>(m_freeTaskList.getNode(0U));
            char path[64];
            if (s_resultTypes[kind] == 2) {
                char suffix[16];
                if (s_costumeMasks[kind] & (1 << (p5 & Costume_Mask))) {
                    sprintf(suffix, "%s%02d", s_resultSuffix, p5 & Costume_Mask);
                } else {
                    sprintf(suffix, "%s00", s_resultSuffix);
                }
                makePath(path, s_fighterPaths[kind], suffix, false);
                newTask->init(path, kind, p5, resourceType, 0xFF, 0xFF, false, Heaps::FighterTechqniq, 3, -1, false);
            } else {
                makePath(path, s_fighterPaths[kind], s_resultSuffix, false);
                newTask->init(path, kind, 0xFF, resourceType, 0xFF, 0xFF, false, Heaps::FighterTechqniq, 3, -1, false);
            }
            m_freeTaskList.remove(newTask);
            m_activeTaskList.addTail(newTask);
        }
        break;
    }
    case Resource_Kirby: {
        if (s_kirbyModelTypes[kind] == 0) {
            return false;
        }
        ftDataTaskResource* task = searchTaskAnyModel(kind, resourceType, p5);
        if (task != NULL) {
            task->m_ref.m_count++;
        } else {
            ftDataTaskResource* freeTask = (0, static_cast<ftDataTaskResource*>(m_freeTaskList.getNode(0U)));
            char path[64];
            sprintf(path, "/fighter/%s", s_kirbyPaths[kind]);
            freeTask->init(path, kind, 0xFF, resourceType, 0xFF, 0xFF, p8, heap, 3, -1, false);
            m_freeTaskList.remove(freeTask);
            m_activeTaskList.addTail(freeTask);
        }
        break;
    }
    case Resource_KirbyModel: {
        if (s_kirbyModelTypes[kind] == 0 || p5 == Costume_Dark) {
            return false;
        }
        newTask = static_cast<ftDataTaskResource*>(m_freeTaskList.getNode(0U));
        char path[64];
        if (p5 & Costume_Spy) {
            makePath(path, s_kirbyPaths[kind], s_spySuffix, false);
        } else if (s_kirbyModelTypes[kind] == 1) {
            char suffix[16];
            sprintf(suffix, "%02d", p5 & Costume_Mask);
            makePath(path, s_kirbyPaths[kind], suffix, false);
        } else {
            makePath(path, s_kirbyPaths[kind], "00", false);
        }
        newTask->init(path, kind, p5, Resource_KirbyModel, p2, p3, p8, heap, 3, -1, false);
        m_freeTaskList.remove(newTask);
        m_activeTaskList.addTail(newTask);
        break;
    }
    case Resource_KirbySound: {
        if (lbl_27_rodata_1D3C[kind] == SoundGroup_None) {
            return false;
        }
        ftDataTaskResource* task = searchTaskAnyModel(kind, resourceType, p5);
        if (task != NULL) {
            task->m_ref.m_count++;
        } else {
            switch (kind) {
            case Fighter_PokeTrainer:
            case Fighter_PokeLizardon:
            case Fighter_PokeZenigame:
            case Fighter_PokeFushigisou:
                // The Pokemon share one sound group.
                if (searchTaskAnyModel(Fighter_PokeLizardon, resourceType, p5) != NULL ||
                    searchTaskAnyModel(Fighter_PokeZenigame, resourceType, p5) != NULL ||
                    searchTaskAnyModel(Fighter_PokeFushigisou, resourceType, p5) != NULL) {
                    return false;
                }
                break;
            case Fighter_Sheik:
            case Fighter_SZeroSuit:
                return false;
            }
            int handle = g_sndSystem->loadSoundGroup(static_cast<SndGroupID>(lbl_27_rodata_1D3C[kind]), 3, true);
            OSReport("load kirby copy sound kind:%d ret:%x\n", kind, handle);
            ftDataTaskResource* freeTask = static_cast<ftDataTaskResource*>(m_freeTaskList.getNode(0U));
            freeTask->init(NULL, kind, 0xFF, Resource_KirbySound, 0xFF, 0xFF, false, heap, 3, handle, false);
            m_freeTaskList.remove(freeTask);
            m_compTaskList.addTail(freeTask);
        }
        break;
    }
    }
    return true;
}

// The loaded resource of a finished task goes to its owner: the common data, the fighter data and its items, the slots.
void ftDataProvider::comp(ftDataTaskResource* task) {
    switch (task->unk33_0) {
    case Resource_Common: {
        ftDataCommon* dataCommon = static_cast<ftDataCommon*>(task->m_archiveItem.getData("dataCommon"));
        g_soCommonDataAccesser.setResFileTex(task->m_archiveItem.getResFile(Data_Type_Tex, 0, 0, 0xFFFFFFFF));
        g_soCommonDataAccesser.setResFileAnim(task->m_archiveItem.getResFile(Data_Type_Anim, 0, 0, 0xFFFFFFFF));
        g_soCommonDataAccesser.setupCommonParam(reinterpret_cast<soCommonParam**>(dataCommon));
        ftCommonDataAccesser::setupCommon(dataCommon);
        int size;
        void* aiData = task->m_archiveItem.getData(Data_Type_Misc, 1, &size, 0, -1);
        aiMgr::pacCmnRegist(aiData, size, false);
        break;
    }
    case Resource_Fighter: {
        task->m_archiveItem.resolve(m_commonTask.m_archiveItem.m_resourceId);
        void* data = task->m_archiveItem.getData("data");
        fn_27_1455FC(task->m_kind, data);
        reqItem(static_cast<ftKind>(task->m_kind));
        break;
    }
    case Resource_Kirby: {
        int size = 0;
        if (task->m_archiveItem.getData(Data_Type_Misc, 0, &size, 0, -1) != NULL) {
            task->m_archiveItem.resolve(m_commonTask.m_archiveItem.m_resourceId);
        }
        break;
    }
    }
    fn_27_1220DC(g_ftSlotManager, task->unk31, task->unk32, task->unk33_0, task->m_kind, task->unk30, task->m_archiveItem.m_resourceId);
}

void ftDataProvider::remove(ftKind kind, int p2, int p3, int resourceType, u8 p5, bool cancel) {
    bool isNotifySlot = false;
    switch (resourceType) {
    case Resource_Module:
        if (removeResourceTask(searchTask(kind, 0xFF, 0xFF, resourceType, p5), cancel) == true) {
            const char* moduleName = s_moduleNames[kind];
            if (moduleName != NULL) {
                gfModuleManager::getInstance()->destroy(moduleName);
            }
        }
        break;
    case Resource_Fighter:
        if (removeResourceTask(searchTask(kind, 0xFF, 0xFF, resourceType, p5), cancel) == true) {
            ftCommonDataAccesser::reset(kind);
            isNotifySlot = true;
        }
        break;
    case Resource_PokeTrainerEffect:
        if (removeResourceTask(searchTask(kind, 0xFF, 0xFF, resourceType, p5), cancel) == true) {
            isNotifySlot = true;
        }
        break;
    case Resource_PokeTrainerSound:
    case Resource_Sound: {
        ftDataTaskResource* task = searchTask(kind, p2, 0xFF, resourceType, p5);
        int handle = task->unk2C;
        if (removeResourceTask(task, cancel) == true) {
            int soundKind = kind;
            if (resourceType == Resource_PokeTrainerSound) {
                soundKind = Fighter_PokeTrainer;
            }
            if (ftInfo::getInstance()->getSoundGroupId(soundKind) != SoundGroup_None && handle >= 0) {
                OSReport("free fighter sound kind:%d \n", soundKind);
                fn_27_141840()->freeGroup(handle, 3);
            }
        }
        break;
    }
    case Resource_Model:
        if (removeResourceTask(searchTask(kind, p2, 0xFF, resourceType, p5), cancel) == true) {
            isNotifySlot = true;
        }
        break;
    case Resource_Etc:
    case Resource_Motion:
    case Resource_MotionEtc:
        if (removeResourceTask(searchTask(kind, p2, 0xFF, resourceType, p5), cancel) == true) {
            isNotifySlot = true;
        }
        break;
    case Resource_Final:
        if (removeResourceTask(searchTask(kind, p2, 0xFF, resourceType, p5), cancel) == true) {
            isNotifySlot = true;
        }
        break;
    case Resource_Entry:
        if (s_entryTypes[kind] == 0) {
            break;
        }
        if (removeResourceTask(searchTask(kind, p2, 0xFF, resourceType, p5), cancel) == true) {
            isNotifySlot = true;
        }
        break;
    case Resource_Result:
        if (s_resultTypes[kind] == 0) {
            break;
        }
        if (removeResourceTask(searchTask(kind, p2, 0xFF, resourceType, p5), cancel) == true) {
            isNotifySlot = true;
        }
        break;
    case Resource_Kirby:
        if (removeResourceTask(searchTask(kind, 0xFF, 0xFF, resourceType, p5), cancel) == true) {
            isNotifySlot = true;
        }
        break;
    case Resource_KirbyModel:
        if (s_kirbyModelTypes[kind] == 0) {
            break;
        }
        if (removeResourceTask(searchTask(kind, p2, p3, resourceType, p5), cancel) == true) {
            isNotifySlot = true;
        }
        break;
    case Resource_KirbySound: {
        ftDataTaskResource* task = searchTask(kind, 0xFF, 0xFF, resourceType, p5);
        int handle = task->unk2C;
        if (removeResourceTask(task, cancel) == true) {
            if (ftInfo::getInstance()->getKirbySoundGroupId(kind) != SoundGroup_None && handle >= 0) {
                fn_27_141840()->freeGroup(handle, 3);
            }
        }
        break;
    }
    }
    if (isNotifySlot == true) {
        fn_27_1220DC(fn_27_144124(), p2, p3, resourceType, kind, p5, 0xFFFF);
    }
}

void ftDataProvider::process() {
    ftDataTaskResource* task = &m_commonTask;

    if (task->m_state == 3 && fn_27_70004(&task->m_archiveItem) != 0) {
        comp(task);
        task->m_state = 4;
    }
    if (task->m_state == 4) {
        ftDataTaskResource* node = static_cast<ftDataTaskResource*>(m_activeTaskList.getNode(0U));
        while (node != NULL) {
            task = static_cast<ftDataTaskResource*>(node->m_next);
            if (fn_27_70004(&node->m_archiveItem) != 0) {
                comp(node);
                node->m_state = 4;
            }
            if (node->m_state == 4) {
                m_activeTaskList.remove(node);
                m_compTaskList.addTail(node);
            }
            node = task;
        }
    }
}

bool ftDataProvider::isReady() {
    utArchiveManager* arcManager = soArchiveDb::getManager(0);
    if (arcManager->isExistRemoveTask() == 1U || arcManager->isExistCancelTask() == 1U) {
        return false;
    }
    return true;
}

void* ftDataProvider::getBinData(int p2, int p4, ftKind kind, int fileIndex, int p5, int* size) {
    ftDataTaskResource* task = searchList(&m_compTaskList, kind, p2, 0xFF, p4, 0xFF);
    if (task != NULL) {
        return task->m_archiveItem.getData(Data_Type_Misc, fileIndex, size, 0, p5);
    }
    return NULL;
}

bool ftDataProvider::isExistEffect(u32 resourceId, u32 p2) {
    if (resourceId != 0xFFFF) {
        ftDataTaskResource* task = searchResource(&m_compTaskList, resourceId);
        if (task != NULL) {
            if (p2 == 1 && task->m_ref.m_count > 1) {
                return false;
            }
            return task->m_archiveItem.isExistEffect();
        }
    }
    return false;
}

bool ftDataProvider::removeResourceTask(ftDataTask* task, bool cancel) {
    if (task->tryRemove(cancel) == true) {
        m_activeTaskList.removeExist(task);
        m_compTaskList.removeExist(task);
        m_freeTaskList.addTail(task);
        return true;
    }
    return false;
}

void ftDataProvider::ftDataTask::remove(bool) {
    m_ref.m_count = 0;
    m_state = 0;
}

ftDataProvider::ftDataTaskResource::ftDataTaskResource() : m_archiveItem(0) {
    unk24 = 0xFF;
    unk28 = NULL;
    unk2C = -1;
}

void ftDataProvider::ftDataTaskResource::remove(bool cancel) {
    ftDataTask::remove(cancel);
    if (unk28 != NULL) {
        gfHeapManager::free(unk28);
        unk28 = NULL;
    }
    unk2C = -1;
    unk30 = 0;
    m_archiveItem.unload(cancel);
    m_archiveItem.init();
}

void ftDataProvider::ftDataTaskResource::init(const char* path, long kind, u8 p3, u8 p4, u8 p5, u8 p6, bool p7, srHeapType heap, u8 state, long p10, bool p11) {
    m_kind = kind;
    unk30 = p3;
    unk31 = p5;
    unk32 = p6;
    m_state = state;
    unk24 = heap;
    unk33_7 = p7;
    unk33_0 = p4;
    unk2C = p10;
    if (path != NULL) {
        size_t length = strlen(path) + 1;
        unk28 = (char*)gfHeapManager::alloc(heap, length);
        strcpy(unk28, path);
        int offset = 0;
        switch (p4) {
        case 6:
        case 7:
            switch (kind) {
            case 3:
            case 5:
            case 11:
            case 13:
            case 14:
            case 24:
            case 29:
            case 30:
            case 31:
            case 48:
                offset = 1;
                break;
            }
            break;
        }
        m_archiveItem.reqLoad(path, heap, p7, offset, p11, 0x1F, true);
    }
    m_ref.m_count++;
}

void ftDataProvider::removeMask(ftKind kind, int p2, int p3, u32 mask, u8 p5, bool cancel) {
    if (mask & 0x1) {
        remove(kind, p2, p3, 0, p5, cancel);
    }
    if (mask & 0x2) {
        remove(kind, p2, p3, 1, p5, cancel);
    }
    if (mask & 0x4) {
        remove(kind, p2, p3, 2, p5, cancel);
    }
    if (mask & 0x8) {
        remove(kind, p2, p3, 3, p5, cancel);
    }
    if (mask & 0x10) {
        remove(kind, p2, p3, 4, p5, cancel);
    }
    if (mask & 0x20) {
        remove(kind, p2, p3, 5, p5, cancel);
    }
    if (mask & 0x40) {
        remove(kind, p2, p3, 6, p5, cancel);
    }
    if (mask & 0x80) {
        remove(kind, p2, p3, 7, p5, cancel);
    }
    if (mask & 0x100) {
        remove(kind, p2, p3, 8, p5, cancel);
    }
    if (mask & 0x200) {
        remove(kind, p2, p3, 9, p5, cancel);
    }
    if (mask & 0x400) {
        remove(kind, p2, p3, 10, p5, cancel);
    }
    if (mask & 0x800) {
        remove(kind, p2, p3, 11, p5, cancel);
    }
    if (mask & 0x1000) {
        remove(kind, p2, p3, 12, p5, cancel);
    }
    if (mask & 0x2000) {
        remove(kind, p2, p3, 13, p5, cancel);
    }
    if (mask & 0x4000) {
        remove(kind, p2, p3, 14, p5, cancel);
    }
    if (mask & 0x8000) {
        remove(kind, p2, p3, 15, p5, cancel);
    }
}

bool ftDataProvider::isFinishMask(ftKind kind, int p2, int p3, u32 mask, u32 p5, u32 checkSound) {
    if (mask & 0x1) {
        if (!isFinish(kind, p2, p3, 0, p5, checkSound)) {
            return false;
        }
    }
    if (mask & 0x2) {
        if (!isFinish(kind, p2, p3, 1, p5, checkSound)) {
            return false;
        }
    }
    if (mask & 0x4) {
        if (!isFinish(kind, p2, p3, 2, p5, checkSound)) {
            return false;
        }
    }
    if (mask & 0x8) {
        if (!isFinish(kind, p2, p3, 3, p5, checkSound)) {
            return false;
        }
    }
    if (mask & 0x10) {
        if (!isFinish(kind, p2, p3, 4, p5, checkSound)) {
            return false;
        }
    }
    if (mask & 0x20) {
        if (!isFinish(kind, p2, p3, 5, p5, checkSound)) {
            return false;
        }
    }
    if (mask & 0x40) {
        if (!isFinish(kind, p2, p3, 6, p5, checkSound)) {
            return false;
        }
    }
    if (mask & 0x80) {
        if (!isFinish(kind, p2, p3, 7, p5, checkSound)) {
            return false;
        }
    }
    if (mask & 0x100) {
        if (!isFinish(kind, p2, p3, 8, p5, checkSound)) {
            return false;
        }
    }
    if (mask & 0x200) {
        if (!isFinish(kind, p2, p3, 9, p5, checkSound)) {
            return false;
        }
    }
    if (mask & 0x400) {
        if (!isFinish(kind, p2, p3, 10, p5, checkSound)) {
            return false;
        }
    }
    if (mask & 0x800) {
        if (!isFinish(kind, p2, p3, 11, p5, checkSound)) {
            return false;
        }
    }
    if (mask & 0x1000) {
        if (!isFinish(kind, p2, p3, 12, p5, checkSound)) {
            return false;
        }
    }
    if (mask & 0x2000) {
        if (!isFinish(kind, p2, p3, 13, p5, checkSound)) {
            return false;
        }
    }
    if (mask & 0x4000) {
        if (!isFinish(kind, p2, p3, 14, p5, checkSound)) {
            return false;
        }
    }
    if (mask & 0x8000) {
        if (!isFinish(kind, p2, p3, 15, p5, checkSound)) {
            return false;
        }
    }
    return true;
}

u32 ftDataProvider::reqMask(ftKind kind, int p2, int p3, u32 mask, u8 p5, srHeapType heap, bool p7, bool p8) {
    u32 requested = 0;
    if (mask & 0x1) {
        if (req(kind, p2, p3, 0, p5, heap, p7, p8) == true) {
            requested |= 0x1;
        }
    }
    if (mask & 0x2) {
        if (req(kind, p2, p3, 1, p5, heap, p7, p8) == true) {
            requested |= 0x2;
        }
    }
    if (mask & 0x4) {
        if (req(kind, p2, p3, 2, p5, heap, p7, p8) == true) {
            requested |= 0x4;
        }
    }
    if (mask & 0x8) {
        if (req(kind, p2, p3, 3, p5, heap, p7, p8) == true) {
            requested |= 0x8;
        }
    }
    if (mask & 0x10) {
        if (req(kind, p2, p3, 4, p5, heap, p7, p8) == true) {
            requested |= 0x10;
        }
    }
    if (mask & 0x20) {
        if (req(kind, p2, p3, 5, p5, heap, p7, p8) == true) {
            requested |= 0x20;
        }
    }
    if (mask & 0x40) {
        if (req(kind, p2, p3, 6, p5, heap, p7, p8) == true) {
            requested |= 0x40;
        }
    }
    if (mask & 0x80) {
        if (req(kind, p2, p3, 7, p5, heap, p7, p8) == true) {
            requested |= 0x80;
        }
    }
    if (mask & 0x100) {
        if (req(kind, p2, p3, 8, p5, heap, p7, p8) == true) {
            requested |= 0x100;
        }
    }
    if (mask & 0x200) {
        if (req(kind, p2, p3, 9, p5, heap, p7, p8) == true) {
            requested |= 0x200;
        }
    }
    if (mask & 0x400) {
        if (req(kind, p2, p3, 10, p5, heap, p7, p8) == true) {
            requested |= 0x400;
        }
    }
    if (mask & 0x800) {
        if (req(kind, p2, p3, 11, p5, heap, p7, p8) == true) {
            requested |= 0x800;
        }
    }
    if (mask & 0x1000) {
        if (req(kind, p2, p3, 12, p5, heap, p7, p8) == true) {
            requested |= 0x1000;
        }
    }
    if (mask & 0x2000) {
        if (req(kind, p2, p3, 13, p5, heap, p7, p8) == true) {
            requested |= 0x2000;
        }
    }
    if (mask & 0x4000) {
        if (req(kind, p2, p3, 14, p5, heap, p7, p8) == true) {
            requested |= 0x4000;
        }
    }
    if (mask & 0x8000) {
        if (req(kind, p2, p3, 15, p5, heap, p7, p8) == true) {
            requested |= 0x8000;
        }
    }
    return requested;
}

extern "C" const char* lbl_27_rodata_1320[0x53];

bool ftDataProvider::isFinish(ftKind kind, int p2, int p3, int resourceType, u32 p5, u32 checkSound) {
    switch (resourceType) {
    case 0: {
        const char* moduleName = lbl_27_rodata_1320[kind];
        if (moduleName != NULL && !g_gfModuleManager->isLoaded(moduleName)) {
            return false;
        }
        return true;
    }
    case 1: {
        if (searchList(&m_compTaskList, kind, 0xFF, 0xFF, resourceType, p5) == NULL) {
            return false;
        }
        ftData* data = g_ftCommonDataAccesser.getData(kind);
        if (data->unk60 != NULL) {
            for (int itemIndex = 0; itemIndex < data->unk60->m_count; itemIndex++) {
                if (g_ftItemEnabled != 0) {
                    if (!itManager::getInstance()->isCompItemKindArchive(data->unk60->m_items[itemIndex], 0, true)) {
                        itManager::getInstance()->preloadItemKindArchive(data->unk60->m_items[itemIndex], 0, itArchive::Temp, true);
                        return false;
                    }
                }
            }
        }
        return true;
    }
    case 3:
        if (checkSound == 1) {
            return g_sndSystem->isFinishLoad1(lbl_27_rodata_1C60[kind]);
        }
        return true;
    case 2:
        if (checkSound == 1) {
            return g_sndSystem->isFinishLoad1(lbl_27_rodata_1C60[0x1C]);
        }
        return true;
    case 9:
        if (checkSound == 1) {
            return g_sndSystem->isFinishLoad1(lbl_27_rodata_1D3C[kind]);
        }
        return true;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
        return searchList(&m_compTaskList, kind, p2, p3, resourceType, p5) != NULL;
    }
    return false;
}

#include <ft/ft_slot_manager.h>
// TODO: clean up, give variables real names
namespace jj_141448 {

struct ResBase { char pad[0x14]; };
class ftDataTaskResource : public ResBase {
public:
    virtual void isNull();
    virtual void at(s32 index);
};

extern "C" {
extern unsigned char lbl_27_data_2BAC0[];
extern unsigned char lbl_27_data_2BB78[];
extern unsigned char lbl_27_data_2BAE8[];
extern void* g_ftDataProvider;

void __ct__13soArchiveItemFUl(void* self, int v);
void* __ct__Q214ftDataProvider18ftDataTaskResourceFv(void* self);
void* __dt__Q214ftDataProvider18ftDataTaskResourceFv(void* self, int shouldDelete);
void __construct_array(void* base, void* ctor, void* dtor, unsigned long size, unsigned long count);
}

extern "C" void* __ct__14ftDataProviderFv(unsigned char* p) {
    *(void**)(p + 0x0) = lbl_27_data_2BAC0;
    *(void**)(p + 0x10) = lbl_27_data_2BB78;
    p[0xc] = 0;
    p[0x14] = 0;
    *(void**)(p + 0x18) = lbl_27_data_2BAE8;
    __ct__13soArchiveItemFUl(p + 0x20, 0);
    *(int*)(p + 0x28) = 0xff;
    *(int*)(p + 0x2c) = 0;
    *(int*)(p + 0x30) = -1;
    __construct_array(p + 0x38, (void*)__ct__Q214ftDataProvider18ftDataTaskResourceFv, (void*)__dt__Q214ftDataProvider18ftDataTaskResourceFv, 0x34, 0x50);
    *(int*)(p + 0x1078) = -1;
    p[0x10a0] = 1;
    g_ftDataProvider = p;
    *(int*)(p + 0x108c) = 0;
    *(int*)(p + 0x1088) = 0;
    *(int*)(p + 0x1090) = 0;
    *(int*)(p + 0x1098) = 0;
    *(int*)(p + 0x1094) = 0;
    *(int*)(p + 0x109c) = 0;
    *(int*)(p + 0x1080) = 0;
    *(int*)(p + 0x107c) = 0;
    *(int*)(p + 0x1084) = 0;
    ((ftDataTaskResource*)(p + 4))->at(0);

    s32 offset;
    s32 i = 0;
    offset = 0;
    do {
        ((ftDataTaskResource*)((unsigned long)(p + 0x38) + offset))->at(0);
        ((utList*)(p + 0x107c))->addTail((utListNode*)((unsigned long)p + offset + 0x38));
        i++;
        offset += 0x34;
    } while (i < 0x50);
    return p;
}
}

// Loads the common fighter archive, or takes over the one the caller already has in memory.
void ftDataProvider::reqCommon(u32 data, u32 size, int heap) {
    if (m_commonTask.m_ref.m_count == 0) {
        if (data != 0) {
            m_commonTask.m_archiveItem.add(reinterpret_cast<void*>(data), size, static_cast<srHeapType>(heap));
        } else {
            m_commonTask.m_archiveItem.reqLoad(s_commonPath, static_cast<srHeapType>(heap), 0, 0, 0, 0xFF, true);
        }
        m_commonTask.m_state = 3;
        m_commonTask.unk24 = heap;
        m_commonTask.unk31 = 0;
        m_commonTask.unk33_0 = Resource_Common;
        m_commonSoundGroup = -1;
    }
    m_commonTask.m_ref.m_count++;
}

// TODO: clean up, give variables real names
namespace jj_141840 {

extern "C" sndSystem* fn_27_141840() {
    return g_sndSystem;
}
}

// TODO: clean up, give variables real names
namespace jj_143B14 {

extern gfModuleManager* g_gfModuleManager;

gfModuleManager* gfModuleManager::getInstance()
{
    return g_gfModuleManager;
}
}

// TODO: clean up, give variables real names
namespace jj_143B34 {
extern "C" {
extern unsigned char g_ftInfo[0xC];

void *getInstance__6ftInfoFv() {
    return &g_ftInfo;
}
}
}

// TODO: clean up, give variables real names
namespace jj_144124 {

extern "C" ftSlotManager* fn_27_144124()
{
    return g_ftSlotManager;
}
}


// Two header-level records {0xFF, 0} and {0xFF, 1} that every unit of this kind carries (see sc_prize_info).
// HYPOTHESIS: their type and names; only the values are known.
struct ftDataProviderEntry {
    int m_id;
    int m_flag;
    ftDataProviderEntry(int id, int flag) : m_id(id), m_flag(flag) { }
};
static ftDataProviderEntry s_dataProviderEntry0(0xFF, 0);
static ftDataProviderEntry s_dataProviderEntry1(0xFF, 1);
