#include <mt/mt_matrix.h>
#include <nw4r/g3d/g3d_scnmdlsmpl.h>
#include <ec/ec_trace_mgr.h>
#include <ec/ec_mgr.h>
#include <gf/gf_copyefb.h>
#include <gm/gm_global.h>
#include <gf/gf_heap_manager.h>
#include <revolution/MTX/mtx.h>
#include <sr/sr_common.h>
#include <types.h>
#include <string.h>

// ecMgr::loadResource (the map name); st_loader_stage.cpp calls it by this stand-in name.
extern "C" void fn_8005EA4C(ecMgr* mgr, int resourceId, void* data, u32 size, int unk1, int unk2);

// HYPOTHESIS: untyped placeholders for the zero-initialized .bss of this unit, sizes and order from the original layout.
Mtx lbl_80497810 __attribute__((aligned(8))) = { 0 };
const void** lbl_80497840[0x138] __attribute__((aligned(8))) = { 0 };
extern const u8 lbl_80407060[];
extern const void* lbl_80449F98[];

// HYPOTHESIS: untyped placeholders for the zero-initialized .sbss of this unit, sizes and order from the original layout.
ecMgr* g_ecMgr = 0;
unsigned char lbl_805A014C[0x4] __attribute__((aligned(4))) = { 0 };
unsigned char lbl_805A0150[0x4] __attribute__((aligned(4))) = { 0 };
unsigned char lbl_805A0154[0x4] __attribute__((aligned(4))) = { 0 };
unsigned char lbl_805A0158[0x4] __attribute__((aligned(4))) = { 0 };
unsigned char lbl_805A015C[0x4] __attribute__((aligned(4))) = { 0 };
unsigned char lbl_805A0160[0x4] __attribute__((aligned(4))) = { 0 };
ecEffectWork* lbl_805A0164 = 0;
unsigned char lbl_805A0168[0x8] __attribute__((aligned(4))) = { 0 };
extern const char lbl_8059DAD0[3];

ecResource::ecResource() {
    unk0 = 0;
    unk4 = 0;
    unk8 = 0;
    unkC = 0;
}

ecResource::~ecResource() {
    release(false);
}

ecEffectWork::ecEffectWork() { }

void ecMgr::create(u32 count, u32 resources, u32 limit) {
    const void** data;
    const u8* sizes;
    const void*** entries;
    u32 size;
    sizes = lbl_80407060;
    entries = lbl_80497840;
    data = lbl_80449F98;
    u32 offset = 1;
    for (u32 i = 0; i < 0x137; i++, entries++, sizes++) {
        size = *sizes;
        if (!size) {
            *entries = 0;
        } else {
            *entries = &data[offset];
            offset += size;
        }
    }
    PSMTXIdentity(lbl_80497810);
    if (!g_ecMgr) {
        g_ecMgr = new (Heaps::Effect) ecMgr(count, resources, limit);
    }
}

// names of the effect resources, by resource ID
static const char* s_effectResourceNames[] = {
    "SYSTEM", "F_MARIO", "F_DONKEY", "F_LINK", "F_SAMUS", "F_YOSHI", "F_KIRBY", "F_FOX", "F_PIKACHU", "F_LUIGI",
    "F_CAPTAIN", "F_NESS", "F_KOOPA", "F_PEACH", "F_ZELDA", "F_SHEIK", "F_POPO", "F_NANA", "F_MARTH", "F_GAMEWATCH",
    "F_FALCO", "F_GANON", "F_WARIO", "F_METAKNIGHT", "F_PIT", "F_SZEROSUIT", "F_PIKMIN", "F_LUCAS", "F_DIDDY",
    "F_POKETRAINER", "F_POKELIZARDON", "F_POKEZENIGAME", "F_POKEFUSHIGISOU", "F_DEDEDE", "F_LUCARIO", "F_IKE",
    "F_ROBOT", "F_PRA_MAI", "F_PURIN", "F_MEWTWO", "F_ROY", "F_DR_MARIO", "F_TOONLINK", "F_TOON_ZELDA",
    "F_TOON_SHEIK", "F_WOLF", "F_DIXIE", "F_SNAKE", "F_SONIC", "F_GKOOPA", "STG_BATTLE_FIELD", "STG_FINAL",
    "STG_DOLPIC", "STG_MANSION", "STG_MARIOPAST", "STG_KART", "STG_DONKEY", "STG_JUNGLE", "STG_PIRATES", "",
    "STG_NORFAIR", "STG_ORPHEON", "STG_CRAYON", "STG_HALBERD", "", "", "", "", "STG_STARFOX", "STG_STADIUM",
    "STG_TENGAN", "STG_FZERO", "STG_ICE", "STG_GW", "STG_EMBLEM", "STG_EMBLEM_00", "STG_EMBLEM_01", "STG_MADEIN",
    "STG_EARTH", "STG_PALUTENA", "STG_FAMICOM", "STG_NEWPORK", "STG_VILLAGE", "STG_METALGEAR", "STG_GREENHILL",
    "STG_PICTCHAT", "STG_PLANKTON", "", "", "", "STG_DXSHRINE", "STG_DXYORSTER", "STG_DXGARDEN", "STG_DXONETT",
    "STG_DXGREENS", "STG_DXPSTADIUM", "STG_DXRCRUISE", "STG_DXCORNERIA", "STG_DXBIGBLUE", "STG_DXZEBES", "STG_OLDIN",
    "STG_HOMERUN", "STG_STAGEEDIT", "AdvCloud", "AdvJungle", "AdvRiver", "AdvGrass", "AdvZoo", "AdvFortress",
    "AdvLakeside", "AdvCave", "AdvRuinfront", "AdvRuin", "AdvWild", "AdvCliff", "AdvHalberdOut", "AdvHalberdIn",
    "AdvAncientOut", "AdvFactory", "AdvDimension", "AdvStadium", "AdvHalberdSide", "AdvStore", "AdvFlyingPlate",
    "AdvEscape", "E_kuribo", "E_patapata", "E_hammerbros", "E_killer", "E_met", "E_karon", "E_dekakuribo", "E_blowm",
    "E_ploum", "E_gal", "E_galthunder", "E_galfire", "E_galice", "E_melorin", "E_popperam", "E_whauel", "E_bitan",
    "E_mechcannon", "E_mizuo", "E_roada", "E_bombhead", "E_blossa", "E_gyraan", "E_bucyulus", "E_tautau", "E_bubot",
    "E_flows", "E_aroaros", "E_botron", "E_jyakeel", "E_dyeburn", "E_torista", "E_wiiems", "E_ghamgha", "E_kyan",
    "E_pacci", "E_faulong", "E_deathpod", "E_byushi", "E_spar", "E_kokkon", "E_jdus", "E_arrians", "E_mite",
    "E_shelly", "E_ngagog", "E_gunnatter", "E_cymal", "E_teckin", "E_cataguard", "E_siralamos", "E_boobas", "E_arman",
    "E_prim", "E_waddledee", "E_waddledoo", "E_bladeknight", "E_brontoburt", "E_robo", "E_bonkers", "E_bosspackun",
    "E_rayquaza", "E_porkystatue", "E_porky", "E_galleom", "E_ridley", "E_duon", "E_metaridley", "E_taboo",
    "E_masterhand", "E_crazyhand", "E_falconflyer", "AST_jugem", "AST_goroh", "AST_joe", "AST_waluigi",
    "AST_resetsan", "AST_nintendogs", "AST_cyborg", "AST_shadow", "AST_excitebike", "AST_devil", "AST_hmbros",
    "AST_metroid", "AST_ast_ridley", "AST_wright", "AST_stafy", "AST_tingle", "AST_katana", "AST_lin",
    "AST_customrobo", "AST_littlemac", "AST_tank", "AST_jeff", "AST_heririn", "AST_barbara", "AST_robin", "AST_saki",
    "AST_kururi", "FinMario", "FinDonkey", "FinLink", "FinToonLink", "FinSamus", "FinYoshi", "FinKirby", "FinFox",
    "FinPikachu", "FinLuigi", "FinCaptain", "FinNess", "FinKoopa", "FinPeach", "FinZelda", "FinIceclimber",
    "FinMarth", "FinGamewatch", "FinGanon", "FinWario", "FinMetaknight", "FinPit", "FinSZerosuit", "FinPikmin",
    "FinLucas", "FinDiddy", "FinPokeTrainer", "FinDedede", "FinLucario", "FinIke", "FinRobot", "FinPurin", "FinWolf",
    "FinSnake", "FinSonic", "SYS_ADV", "SYS_POKEMON", "KbMario", "KbDonkey", "KbLink", "KbSamus", "KbYoshi", "KbFox",
    "KbPikachu", "KbLuigi", "KbCaptain", "KbNess", "KbKoopa", "KbPeach", "KbZelda", "KbSheik", "KbPopo", "KbMarth",
    "KbGamewatch", "KbFalco", "KbGanon", "KbWario", "KbMetaknight", "KbPit", "KbSzerosuit", "KbPikmin", "KbLucas",
    "KbDiddy", "KbPokelizardon", "KbPokezenigame", "KbPokefushigisou", "KbDedede", "KbLucario", "KbIke", "KbRobot",
    "KbPurin", "KbToonlink", "KbWolf", "KbSnake", "KbSonic", "STG_TARGET", "WARIOMAN", "ZAKOBOY", "ZAKOGIRL",
    "ZAKOCHILD", "ZAKOBALL", "coinshooter", "cleargetter", "chararoll", "MU_SEAL", "MU_SLDISPLAY", "MU_NOTICE",
};

// fighter part of an "ef_<name>" resource name: IDs 1-0x31, then 0x12C-0x130
static const char* s_fighterNames[] = {
    "mario", "donkey", "link", "samus", "yoshi", "kirby", "fox", "pikachu", "luigi", "captain", "ness", "koopa",
    "peach", "zelda", "sheik", "popo", "nana", "marth", "gamewatch", "falco", "ganon", "wario", "metaknight", "pit",
    "szerosuit", "pikmin", "lucas", "diddy", "poketrainer", "pokelizardon", "pokezenigame", "pokefushigisou",
    "dedede", "lucario", "ike", "robot", "pra_mai", "purin", "mewtwo", "roy", "dr_mario", "toonlink", "toon_zelda",
    "toon_sheik", "wolf", "dixie", "snake", "sonic", "gkoopa", "warioman", "zakoboy", "zakogirl", "zakochild",
    "zakoball",
};

// stage part of "ef_Stg<name>": IDs 0x32-0x67
static const char* s_stageNames[] = {
    "BattleField", "Final", "Dolpic", "Mansion", "MarioPast", "Kart", "Donkey", "Jungle", "Pirates", "", "Norfair",
    "Orpheon", "Crayon", "Halberd", "", "", "", "", "Starfox", "Stadium", "Tengan", "Fzero", "Ice", "Gw", "Emblem",
    "Emblem00", "Emblem01", "Madein", "Earth", "Palutena", "Famicom", "Newpork", "Village", "Metalgear", "Greenhill",
    "Pictchat", "Plankton", "", "", "", "DxShrine", "DxYorster", "DxGarden", "DxOnett", "DxGreens", "DxPStadium",
    "DxRCruise", "DxCorneria", "DxBigBlue", "DxZebes", "Oldin", "Homerun", "Stageedit", "Target",
};

// Subspace stage part of "ef_Adv<name>": IDs 0x67-0x7C
static const char* s_advStageNames[] = {
    "Cloud", "Jungle", "River", "Grass", "Zoo", "Fortress", "Lakeside", "Cave", "Ruinfront", "Ruin", "Wild", "Cliff",
    "HalberdOut", "HalberdIn", "AncientOut", "Factory", "Dimension", "Stadium", "HalberdSide", "Store", "FlyingPlate",
    "Escape",
};

// Subspace enemy part of "ef_<name>": IDs 0x7D-0xC4
static const char* s_enemyNames[] = {
    "kuribo", "patapata", "hammerbros", "killer", "met", "karon", "dekakuribo", "blowm", "ploum", "gal", "galthunder",
    "galfire", "galice", "melorin", "popperam", "whauel", "bitan", "mechcannon", "mizuo", "roada", "bombhead",
    "blossa", "gyraan", "bucyulus", "tautau", "bubot", "flows", "aroaros", "botron", "jyakeel", "dyeburn", "torista",
    "wiiems", "ghamgha", "kyan", "pacci", "faulong", "deathpod", "byushi", "spar", "kokkon", "jdus", "arrians",
    "mite", "shelly", "ngagog", "gunnatter", "cymal", "teckin", "cataguard", "siralamos", "boobas", "arman", "prim",
    "waddledee", "waddledoo", "bladeknight", "brontoburt", "robo", "bonkers", "bosspackun", "rayquaza", "porkystatue",
    "porky", "galleom", "ridley", "duon", "metaridley", "taboo", "masterhand", "crazyhand", "falconflyer",
};

// assist trophy part of "ef_<name>": IDs 0xC5-0xDF
static const char* s_assistNames[] = {
    "jugem", "goroh", "joe", "waluigi", "resetsan", "nintendogs", "cyborg", "shadow", "excitebike", "devil", "hmbros",
    "metroid", "ast_ridley", "wright", "stafy", "tingle", "katana", "lin", "customrobo", "littlemac", "tank", "jeff",
    "heririn", "barbara", "robin", "saki", "kururi",
};

// Maps an effect resource name to its resource ID: the menu and Target Smash names, then "ef_Stg<stage>",
// "ef_Adv<stage>", "ef_common", "ef_advcommon", "ef_pokemon" and "ef_<fighter, enemy, assist trophy, Final Smash,
// Kirby hat or item name>"; 0x137 when it is unknown.
u32 ecMgr::searchResourceID(char* name) {
    int id = 0x137;
    if (strcmp(name, "mu_seal") == 0) {
        id = 0x134;
    } else if (strcmp(name, "mu_sldisplay") == 0) {
        id = 0x135;
    } else if (strcmp(name, "mu_notice") == 0) {
        id = 0x136;
    } else if (strcmp(name, "ef_StgTarget") == 0) {
        id = 0x12B;
    } else if (name[0] == 'e' && name[1] == 'f' && name[2] == '_') {
        if (name[3] == 'S' && name[4] == 't' && name[5] == 'g') {
            for (u32 i = 0; i < sizeof(s_stageNames) / sizeof(s_stageNames[0]); i++) {
                if (strcmp(name + 6, s_stageNames[i]) == 0) {
                    id = i + 0x32;
                    break;
                }
            }
        }
        if (name[3] == 'A' && name[4] == 'd' && name[5] == 'v') {
            for (u32 i = 0; i < sizeof(s_advStageNames) / sizeof(s_advStageNames[0]); i++) {
                if (strcmp(name + 6, s_advStageNames[i]) == 0) {
                    id = i + 0x67;
                    break;
                }
            }
        } else if (strcmp(name + 3, "common") == 0) {
            id = 0;
        } else if (strcmp(name + 3, "advcommon") == 0) {
            id = 0x103;
        } else if (strcmp(name + 3, "pokemon") == 0) {
            id = 0x104;
        } else {
            int i;
            for (i = 0; i < 0x31; i++) {
                if (strcmp(name + 3, s_fighterNames[i]) == 0) {
                    id = i + 1;
                    break;
                }
            }
            if (id >= 0x137) {
                for (; i < sizeof(s_fighterNames) / sizeof(s_fighterNames[0]); i++) {
                    if (strcmp(name + 3, s_fighterNames[i]) == 0) {
                        id = i + 0xFB;
                        break;
                    }
                }
            }
            if (id >= 0x137) {
                for (u32 i = 0; i < sizeof(s_enemyNames) / sizeof(s_enemyNames[0]); i++) {
                    if (strcmp(name + 3, s_enemyNames[i]) == 0) {
                        id = i + 0x7D;
                        break;
                    }
                }
            }
            if (id >= 0x137) {
                for (u32 i = 0; i < sizeof(s_assistNames) / sizeof(s_assistNames[0]); i++) {
                    if (strcmp(name + 3, s_assistNames[i]) == 0) {
                        id = i + 0xC5;
                        break;
                    }
                }
            }
            if (id >= 0x137) {
                for (int i = 0xE0; i <= 0x102; i++) {
                    if (strcmp(name + 3, s_effectResourceNames[i]) == 0) {
                        id = i;
                        break;
                    }
                }
            }
            if (id >= 0x137) {
                for (int i = 0x105; i <= 0x12A; i++) {
                    if (strcmp(name + 3, s_effectResourceNames[i]) == 0) {
                        id = i;
                        break;
                    }
                }
            }
            if (id >= 0x137) {
                for (int i = 0x131; i <= 0x133; i++) {
                    if (strcmp(name + 3, s_effectResourceNames[i]) == 0) {
                        id = i;
                        break;
                    }
                }
            }
        }
    }
    return id;
}

void ecMgr::registResource(char* name, void* data, int size, int flag) {
    int id = searchResourceID(name);
    if (id < 0x137) {
        if (unk42) {
            fn_8005EA4C(this, id, 0, 0, true, 0xFF);
        }
        fn_8005EA4C(this, id, data, size, flag != 0, 0xFF);
    }
}

void ecMgr::render() {
    m_traceMgr.renderXlu();
    if (unk6C) {
        u32 index = unk70;
        ecEffectWork* work = &unk60[index];
        for (; index <= unk74; ++index, ++work) {
            if (work->unk7C) {
                work->render();
            }
        }
    }
    if (unk40_) {
        gfHeapManager::getHeap(Heaps::Effect);
    }
}

void ecMgr::setHeapInstance(int heapId) {
    if (heapId == 0xFF) {
        unk48 = 3;
    } else {
        unk48 = heapId;
    }
}

void ecMgr::preSet2dScene(bool enabled) {
    if (enabled) {
        unk54 = unk50 ? unk50 : unk4C;
    } else {
        unk54 = unk4C;
    }
}

void ecMgr::setMdlPriority(u32 handleId, int priority) {
    ecEffectWork* work;
    if (handleId && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == handleId) {
            work = lbl_805A0164;
            goto workFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == handleId) {
                    lbl_805A0164 = current;
                    work = current;
                    goto workFound;
                }
            }
        }
    }
    work = 0;
workFound:
    if (work && work->unk44) {
        nw4r::g3d::ScnMdl* model = work->unk44;
        model->SetPriorityDrawOpa(priority);
        model->SetPriorityDrawXlu(priority);
    }
}

bool ecMgr::isExistEffectResource(u32 resourceId) {
    if (unk6C) {
        u32 index = unk70;
        ecEffectWork* work = &unk60[index];
        for (; index <= unk74; ++index, ++work) {
            if (work->unk7C && work->unk30->unk10 == resourceId) {
                return true;
            }
        }
    }
    return false;
}

void ecMgr::setMdlCalcMtx(u32 handleId, void (*callback)(nw4r::g3d::ScnMdl*, void*), void* userData) {
    ecEffectWork* work;
    if (handleId && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == handleId) {
            work = lbl_805A0164;
            goto workFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == handleId) {
                    lbl_805A0164 = current;
                    work = current;
                    goto workFound;
                }
            }
        }
    }
    work = 0;
workFound:
    if (work) {
        work->set_mdl_calc_mtx(callback, userData);
    }
}

u32 ecMgr::setEffect(EfID effectID, const Vec3f* pos) {
    return setEffect(effectID, static_cast<int>(effectID) >> 16, pos, 0, 0);
}

void ecMgr::setDelay(u32 handleId, int frames) {
    ecEffectWork* work;
    if (handleId && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == handleId) {
            work = lbl_805A0164;
            goto workFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == handleId) {
                    lbl_805A0164 = current;
                    work = current;
                    goto workFound;
                }
            }
        }
    }
    work = 0;
workFound:
    if (work) {
        work->set_delay(frames);
    }
}

void ecMgr::killEffectGroup(u32 group, u32 mask, bool immediate, bool release, int effectKind) {
    if (unk6C) {
        u32 index = unk70;
        ecEffectWork* work = &unk60[index];
        if (group & 0xFF000000) {
            mask |= 0xFF000000;
        }
        group &= mask;
        if (!effectKind) {
            for (; index <= unk74; ++index, ++work) {
                if (work->unk7C && group == (work->unk78 & mask)) {
                    work->end(immediate, release);
                }
            }
        } else {
            for (; index <= unk74; ++index, ++work) {
                if (work->unk7C && group == (work->unk78 & mask)) {
                    int currentEffect = (work->unk30->unk10 << 16) | (work->unk2C & 0xFFFF);
                    if (currentEffect == effectKind) {
                        work->end(immediate, release);
                    }
                }
            }
        }
    }
}

bool ecMgr::isExistEffect(u32 handleId) {
    ecEffectWork* work;
    if (handleId && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == handleId) {
            work = lbl_805A0164;
            goto workFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == handleId) {
                    lbl_805A0164 = current;
                    work = current;
                    goto workFound;
                }
            }
        }
    }
    work = 0;
workFound:
    return work != 0;
}

extern "C" void fn_8005F660(ecMgr* mgr) {}

extern "C" void fn_8005F664(ecMgr* mgr) {}

extern "C" void fn_8005F704(ecMgr* mgr) {}

void ecMgr::setFlatMode(bool flat) {
    unk43 = flat;
}

extern "C" u8 fn_8005F79C(ecMgr* mgr) {
    return mgr->unk43;
}

void ecMgr::setDrawPrio(int prio) {
    if (prio <= 0) {
        unk80 = 0;
    } else {
        unk80 = 1;
    }
}

void ecMgr::pushsetCurrentGroup(u32 group) {
    u8 depth = unk81;
    if (depth < 2) {
        depth++;
        unk81 = depth;
        (&unk84)[depth] = group;
    }
}

void ecMgr::popCurrentGroup() {
    u32 depth = unk81;
    if (depth != 0) {
        depth--;
        unk81 = depth;
        if ((depth & 0xFF) == 0) {
            unk80 = 0;
            unk43 = 0;
        }
    }
}

u32 ecMgr::setEffect(EfID effectID) {
    return setEffect(effectID, static_cast<int>(effectID) >> 16, 0, 0, 0);
}

u32 ecMgr::setEffect(EfID effectID, Vec3f* pos) {
    return setEffect(effectID, static_cast<int>(effectID) >> 16, pos, 0, 0);
}

u32 ecMgr::setEffect(EfID effectID, Vec3f* pos, Vec3f* rot) {
    return setEffect(effectID, static_cast<int>(effectID) >> 16, pos, rot, 0);
}

u32 ecMgr::setEffect(EfID effectID, const Vec3f* pos, const Vec3f* rot, const Vec3f* scale) {
    return setEffect(effectID, static_cast<int>(effectID) >> 16, pos, rot, scale);
}

void ecMgr::setVisible(u32 handleId, bool isVisible) {
    ecEffectWork* work;
    if (handleId && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == handleId) {
            work = lbl_805A0164;
            goto workFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == handleId) {
                    lbl_805A0164 = current;
                    work = current;
                    goto workFound;
                }
            }
        }
    }
    work = 0;
workFound:
    if (work) {
        work->set_visible(isVisible);
    }
}

void ecMgr::setRot(u32 handleId, Vec3f* rot) {
    ecEffectWork* work;
    if (handleId && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == handleId) {
            work = lbl_805A0164;
            goto workFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == handleId) {
                    lbl_805A0164 = current;
                    work = current;
                    goto workFound;
                }
            }
        }
    }
    work = 0;
workFound:
    if (work) {
        work->set_rot(rot);
    }
}

void ecMgr::setScl(u32 handleId, Vec3f* scale) {
    ecEffectWork* work;
    if (handleId && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == handleId) {
            work = lbl_805A0164;
            goto workFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == handleId) {
                    lbl_805A0164 = current;
                    work = current;
                    goto workFound;
                }
            }
        }
    }
    work = 0;
workFound:
    if (work) {
        work->set_scl(scale);
    }
}

void ecMgr::setMdlTexpat(u32 handleId, u32 texpat) {
    ecEffectWork* work;
    if (handleId && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == handleId) {
            work = lbl_805A0164;
            goto workFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == handleId) {
                    lbl_805A0164 = current;
                    work = current;
                    goto workFound;
                }
            }
        }
    }
    work = 0;
workFound:
    if (work) {
        work->set_mdl_texpat(texpat);
    }
}

void ecMgr::setMdlAnmIdx(u32 handleId, u32 anmIdx, s8 anmKind) {
    ecEffectWork* work;
    if (handleId && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == handleId) {
            work = lbl_805A0164;
            goto workFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == handleId) {
                    lbl_805A0164 = current;
                    work = current;
                    goto workFound;
                }
            }
        }
    }
    work = 0;
workFound:
    if (work) {
        work->set_mdl_anm_idx(anmIdx, anmKind);
    }
}

void ecMgr::setMdlEnableUpdate(u32 handleId, bool enable, s8 anmKind) {
    ecEffectWork* work;
    if (handleId && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == handleId) {
            work = lbl_805A0164;
            goto workFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == handleId) {
                    lbl_805A0164 = current;
                    work = current;
                    goto workFound;
                }
            }
        }
    }
    work = 0;
workFound:
    if (work) {
        work->set_mdl_enable_update(enable, anmKind);
    }
}

void ecMgr::setMdlFrame(u32 handleId, float frame, s8 anmKind) {
    ecEffectWork* work;
    if (handleId && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == handleId) {
            work = lbl_805A0164;
            goto workFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == handleId) {
                    lbl_805A0164 = current;
                    work = current;
                    goto workFound;
                }
            }
        }
    }
    work = 0;
workFound:
    if (work) {
        work->set_mdl_frame(frame, anmKind);
    }
}

void ecMgr::setSlowRate(u32 handleId, u32 rate) {
    ecEffectWork* work;
    if (handleId && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == handleId) {
            work = lbl_805A0164;
            goto workFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == handleId) {
                    lbl_805A0164 = current;
                    work = current;
                    goto workFound;
                }
            }
        }
    }
    work = 0;
workFound:
    if (work) {
        work->set_slow_rate(rate);
    }
}

void ecMgr::endEffect(u32 handleId) {
    ecEffectWork* work;
    if (handleId && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == handleId) {
            work = lbl_805A0164;
            goto workFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == handleId) {
                    lbl_805A0164 = current;
                    work = current;
                    goto workFound;
                }
            }
        }
    }
    work = 0;
workFound:
    if (work) {
        work->end(false, false);
    }
}

void ecMgr::setGroundAttach(u32 handleId, grCollisionLineWork* lineWork) {
    ecEffectWork* work;
    if (handleId && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == handleId) {
            work = lbl_805A0164;
            goto workFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == handleId) {
                    lbl_805A0164 = current;
                    work = current;
                    goto workFound;
                }
            }
        }
    }
    work = 0;
workFound:
    if (work) {
        work->set_ground_attach(lineWork);
    }
}

void ecMgr::endEffectGroup(u32 group, u32 mask) {
    if (unk6C) {
        u32 index = unk70;
        ecEffectWork* work = &unk60[index];
        if (group & 0xFF000000) {
            mask |= 0xFF000000;
        }
        group &= mask;
        for (; index <= unk74; ++index, ++work) {
            if (work->unk7C && group == (work->unk78 & mask)) {
                work->end(false, false);
            }
        }
    }
}

void ecMgr::killEffect(u32 handleId, u32 immediate, u32 release) {
    ecEffectWork* work;
    if (handleId && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == handleId) {
            work = lbl_805A0164;
            goto workFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == handleId) {
                    lbl_805A0164 = current;
                    work = current;
                    goto workFound;
                }
            }
        }
    }
    work = 0;
workFound:
    if (work) {
        work->end(immediate, release);
    }
}

void ecMgr::pauseEffectGroup(u32 group, u32 mask) {
    if (unk6C) {
        u32 index = unk70;
        ecEffectWork* work = &unk60[index];
        if (group & 0xFF000000) {
            mask |= 0xFF000000;
        }
        group &= mask;
        for (; index <= unk74; ++index, ++work) {
            if (work->unk7C && group == (work->unk78 & mask)) {
                work->pause();
            }
        }
    }
}

void ecMgr::setVisibleGroup(u32 self, bool isVisible, u32 group, u32 mask) {
    ecMgr* mgr = (ecMgr*)self;
    if (mgr->unk6C) {
        u32 index = mgr->unk70;
        ecEffectWork* work = &mgr->unk60[index];
        if (group & 0xFF000000) {
            mask |= 0xFF000000;
        }
        group &= mask;
        for (; index <= mgr->unk74; ++index, ++work) {
            if (work->unk7C && group == (work->unk78 & mask)) {
                work->set_visible(isVisible);
            }
        }
    }
}

void ecMgr::playEffectGroup(u32 group, u32 mask) {
    if (unk6C) {
        u32 index = unk70;
        ecEffectWork* work = &unk60[index];
        if (group & 0xFF000000) {
            mask |= 0xFF000000;
        }
        group &= mask;
        for (; index <= unk74; ++index, ++work) {
            if (work->unk7C && group == (work->unk78 & mask)) {
                work->play();
            }
        }
    }
}

extern "C" void fn_800610BC(ecMgr* mgr, u32 group, u32 mask, u32 rate) {
    if (mgr->unk6C) {
        u32 index = mgr->unk70;
        ecEffectWork* work = &mgr->unk60[index];
        if (group & 0xFF000000) {
            mask |= 0xFF000000;
        }
        group &= mask;
        for (; index <= mgr->unk74; ++index, ++work) {
            if (work->unk7C && group == (work->unk78 & mask)) {
                work->set_slow_rate(rate);
            }
        }
    }
}

// HYPOTHESIS: ecMgr::exit under its stand-in name, forwarding to the gfTask exit.
extern "C" void fn_8005E6C0() {
    g_ecMgr->exit();
}

void ecMgr::preSetAnmIdx(int chrIndex, int visIndex, int patIndex, int srtIndex, int clrIndex, int shpIndex) {
    *(int*)lbl_805A014C = chrIndex;
    *(int*)lbl_805A0150 = visIndex;
    *(int*)lbl_805A0154 = patIndex;
    *(int*)lbl_805A0158 = srtIndex;
    *(int*)lbl_805A015C = clrIndex;
    *(int*)lbl_805A0160 = shpIndex;
}

void ecMgr::setParent(u32 handleId, nw4r::g3d::ScnMdl* model, const char* nodeName, bool flag) {
    ecEffectWork* work;
    if (handleId && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == handleId) {
            work = lbl_805A0164;
            goto workFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == handleId) {
                    lbl_805A0164 = current;
                    work = current;
                    goto workFound;
                }
            }
        }
    }
    work = 0;
workFound:
    if (work) {
        work->set_parent(model, nodeName, flag);
    }
}

void ecMgr::setParent(u32 handleId, nw4r::g3d::ScnMdl* model, u32 nodeIndex, bool flag) {
    ecEffectWork* work;
    if (handleId && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == handleId) {
            work = lbl_805A0164;
            goto workFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == handleId) {
                    lbl_805A0164 = current;
                    work = current;
                    goto workFound;
                }
            }
        }
    }
    work = 0;
workFound:
    if (work) {
        work->set_parent(model, nodeIndex, flag);
    }
}

// Parents the effect childHandle to the model of the effect parentHandle (node nodeName); the parent's model then
// stops taking a matrix callback, and the child's nesting depth becomes the parent's plus one.
void ecMgr::setParent(u32 childHandle, u32 parentHandle, const char* nodeName, bool flag) {
    ecEffectWork* child;
    if (childHandle && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == childHandle) {
            child = lbl_805A0164;
            goto childFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == childHandle) {
                    lbl_805A0164 = current;
                    child = current;
                    goto childFound;
                }
            }
        }
    }
    child = 0;
childFound:
    ecEffectWork* parent;
    if (parentHandle && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == parentHandle) {
            parent = lbl_805A0164;
            goto parentFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == parentHandle) {
                    lbl_805A0164 = current;
                    parent = current;
                    goto parentFound;
                }
            }
        }
    }
    parent = 0;
parentFound:
    ecEffectWork* modelOwner;
    if (parentHandle && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == parentHandle) {
            modelOwner = lbl_805A0164;
            goto modelOwnerFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == parentHandle) {
                    lbl_805A0164 = current;
                    modelOwner = current;
                    goto modelOwnerFound;
                }
            }
        }
    }
    modelOwner = 0;
modelOwnerFound:
    nw4r::g3d::ScnMdl* model;
    if (modelOwner == NULL) {
        model = NULL;
    } else {
        model = modelOwner->unk44;
    }
    if (!child || !parent || !model) {
        return;
    }
    child->set_parent(model, nodeName, flag);
    parent->set_mdl_calc_mtx(NULL, NULL);
    child->unk80 = parent->unk80;
    if (child->unk80 < 0xFF) {
        child->unk80++;
    }
}

// HYPOTHESIS: ecMgr::changeMdlTex under its stand-in name, forwarding to the effect work.
extern "C" void fn_8006097C(ecMgr* mgr, u32 handleId, const char* a, const char* b, nw4r::g3d::ResFile* file, int flag) {
    ecEffectWork* work;
    if (handleId && mgr->unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == handleId) {
            work = lbl_805A0164;
            goto workFound;
        } else {
            ecEffectWork* current = &mgr->unk60[mgr->unk70];
            for (u32 index = mgr->unk70; index <= mgr->unk74; ++index, ++current) {
                if (current->unk7C == handleId) {
                    lbl_805A0164 = current;
                    work = current;
                    goto workFound;
                }
            }
        }
    }
    work = 0;
workFound:
    if (work) {
        work->change_mdl_tex(a, b, file, flag);
    }
}

void ecMgr::setPos(u32 handleId, Vec3f* pos) {
    ecEffectWork* work;
    if (handleId && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == handleId) {
            work = lbl_805A0164;
            goto workFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == handleId) {
                    lbl_805A0164 = current;
                    work = current;
                    goto workFound;
                }
            }
        }
    }
    work = 0;
workFound:
    if (work) {
        work->set_pos(pos);
    }
}

// HYPOTHESIS: grCollStatus::getTouchLine (main.dol 0x80134524), as declared in gr_collision_body.cpp.
extern "C" grCollisionLineWork* getTouchLineWork__12grCollStatusFQ212grCollStatus7TouchId(grCollStatus* status, int touchId);

void ecMgr::setGroundAttach(u32 handleId, soGroundModule* groundModule) {
    ecEffectWork* work;
    if (handleId && unk6C) {
        if (lbl_805A0164 && lbl_805A0164->unk7C == handleId) {
            work = lbl_805A0164;
            goto workFound;
        } else {
            ecEffectWork* current = &unk60[unk70];
            for (u32 index = unk70; index <= unk74; ++index, ++current) {
                if (current->unk7C == handleId) {
                    lbl_805A0164 = current;
                    work = current;
                    goto workFound;
                }
            }
        }
    }
    work = 0;
workFound:
    if (work) {
        work->set_ground_attach(getTouchLineWork__12grCollStatusFQ212grCollStatus7TouchId(groundModule->getCollStatus(0), 3));
    }
}

// TODO: clean up, give variables real names
extern "C" void setEffect__5ecMgrF4EfIDUlPC5Vec3fPC5Vec3fPC5Vec3f(void);

extern "C" void fn_8005F7FC(void) {
    setEffect__5ecMgrF4EfIDUlPC5Vec3fPC5Vec3fPC5Vec3f();
}

extern "C" void fn_80061510(void) {}

__declspec(section ".ctors") extern void* const fn_80061510_ctor = (void*)fn_80061510;

// TODO: clean up, give variables real names
namespace jj_8005F194 {
extern "C" int fn_8005F194(u8* self, s32 arg1) {
    u32 i = 0;
    u32 low = ((u32)arg1 << 16) >> 16;
    s32 off = 0;
    u8* found;

    for (; i < *(u32*)(self + 0x5C); i++) {
        u8* tbl = *(u8**)(self + 0x58);
        u8* e = tbl + off;
        if (*(u32*)e != 0 && (u32)(arg1 >> 16) == *(u32*)(e + 0x10)) {
            found = tbl + i * 0x18;
            goto done;
        }
        off += 0x18;
    }
    found = 0;
done:
    if (found != 0) {
        u8* p = *(u8**)(found + 0xC);
        p += low << 4;
        if (p[0x1C] & 1) return 1;
    }
    return 0;
}
}

namespace jj_8005F220 {
// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" bool fn_8005F220(void* self, s32 arg1) {
    u32 count = *(u32*)((char*)self + 0x5C);
    u32 i;
    u32 low = (u32)arg1 & 0xFFFF;
    s32 off;
    void* found;

    i = 0;
    off = 0;

    for (; i < count; i++) {
        u32* base = *(u32**)((char*)self + 0x58);
        char* entry = (char*)base + off;
        if (*(s32*)entry != 0 &&
            (u32)(arg1 >> 16) == (u32)*(s32*)(entry + 0x10)) {
            found = (char*)base + i * 0x18;
            goto done;
        }
        off += 0x18;
    }

    found = NULL;

done:
    if (found != NULL) {
        u8* inner = *(u8**)((char*)found + 0xC);
        u8 val = *(u8*)(inner + (low << 4) + 0x1C);
        if (val & 2) {
            return true;
        }
    }
    return false;
}
}

namespace jj_8005F2AC {
// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" bool fn_8005F2AC(void* self, s32 arg1) {
    u32 count = *(u32*)((char*)self + 0x5C);
    u32 i;
    u32 low = (u32)arg1 & 0xFFFF;
    s32 off;
    void* found;
    i = 0;
    off = 0;
    for (; i < count; i++) {
        u32* base = *(u32**)((char*)self + 0x58);
        char* entry = (char*)base + off;
        if (*(s32*)entry != 0 &&
            (u32)(arg1 >> 16) == (u32)*(s32*)(entry + 0x10)) {
            found = (char*)base + i * 0x18;
            goto done;
        }
        off += 0x18;
    }
    found = NULL;
done:
    if (found != NULL) {
        u8* inner = *(u8**)((char*)found + 0xC);
        u8 val = *(u8*)(inner + (low << 4) + 0x1C);
        if (val & 4) return true;
    }
    return false;
}
}

namespace jj_8005F56C {
struct Manager;
extern "C" u8 fn_8005F56C(Manager* self, int group, u32* low, u32* high, f32 value);
}

// HYPOTHESIS: the effect-library texture lookup, declared here as in OGWS nw4r/ef (ef_resource.h, ef_res_texture.h),
// which this tree does not carry.
namespace nw4r {
namespace ef {
struct TextureData {
    char* name;
    u16 width;
    u16 height;
    u32 dataSize;
    u8 format;
    u8 tlutFormat;
    u16 tlutEntries;
    u32 tlutSize;
    u8 mipmap;
    u8 min_filt;
    u8 mag_filt;
    u8 reserved[1];
    void* texture;
};
struct TextureProject;
class ResTexture {
public:
    TextureData* mData;
    explicit ResTexture(TextureData* data = NULL) : mData(data) {}
    ResTexture(const ResTexture& other) : mData(other.mData) {}
    TextureData* ptr() { return mData; }
};
class Resource {
public:
    static Resource* GetInstance();
    ResTexture FindTexture(const char* name, TextureProject* project) const;
};
} // namespace ef
} // namespace nw4r

// HYPOTHESIS: missing from the OpenRVL GXTexture.h; declared as gf_3d_scene.cpp does.
extern "C" void* GXGetTexObjData(const GXTexObj* obj);

// ecMgr::processEffect (gfTask override; name from the sora map): updates the live effects depth by depth (an
// effect parented to another one updates after it), then the traces; on a just frame it also points the "FB"
// effect texture at the frame-buffer copy once.
extern "C" void fn_8005F338(ecMgr* self) {
    float frameDelta = g_GameGlobal->getGameFrameDelta();
    bool isJust = g_GameGlobal->isJustGameFrame();
    if (self->unk6C) {
        int depth = 0;
        if (isJust) {
            u32 low = self->unk64;
            u32 high = 0;
            do {
                depth = jj_8005F56C::fn_8005F56C((jj_8005F56C::Manager*)self, depth, &low, &high, frameDelta);
            } while (depth);
            // MATCH-ONLY: original selects low or 0 with a branchless unsigned compare.
            self->unk70 = low & -(low < self->unk64);
            self->unk74 = high;
        } else {
            do {
                u8 nextDepth = 0;
                u32 index = self->unk70;
                ecEffectWork* work = &self->unk60[index];
                for (; index <= self->unk74; index++, work++) {
                    if (work->unk7C) {
                        if (depth != work->unk80) {
                            if (depth < work->unk80 && !nextDepth) {
                                nextDepth = work->unk80;
                            }
                        } else {
                            work->update_odd(frameDelta);
                        }
                    }
                }
                depth = nextDepth;
            } while (depth);
        }
    }
    if (!isJust) {
        self->m_traceMgr.update_odd(frameDelta);
    } else {
        self->m_traceMgr.update_just();
        if (!lbl_805A0168[0]) {
            GXTexObj texObj;
            bool valid = gfCopyEFBMgr::getInstance()->isValid(1);
            if (valid == true) {
                texObj = *gfCopyEFBMgr::getInstance()->getCopyEFBTex(1);
            }
            if (valid) {
                nw4r::ef::ResTexture tex = nw4r::ef::Resource::GetInstance()->FindTexture(lbl_8059DAD0, NULL);
                if (tex.ptr()) {
                    tex.mData->format = GXGetTexObjFmt(&texObj);
                    tex.mData->width = GXGetTexObjWidth(&texObj);
                    tex.mData->height = GXGetTexObjHeight(&texObj);
                    void* texData = GXGetTexObjData(&texObj);
                    nw4r::ef::TextureData* data = tex.mData;
                    lbl_805A0168[0] = 1;
                    data->texture = texData;
                }
            }
        }
    }
    lbl_805A0164 = 0;
}

namespace jj_800607C8 {
typedef unsigned long u32;

struct Entry {
    char pad[0x44];
    int model;
    char pad48[0x34];
    u32 key;
    u32 tail;
};

extern "C" Entry* lbl_805A0164;

class EcMgr {
public:
    char pad[0x60];
    Entry* entries;
    char pad64[8];
    int active;
    u32 first;
    u32 last;

    Entry* find(u32 key) {
        if (key && active) {
            Entry* entry = lbl_805A0164;
            if (entry && entry->key == key)
                return entry;

            entry = &entries[first];
            for (u32 i = first; i <= last; ++i, ++entry) {
                if (entry->key == key) {
                    lbl_805A0164 = entry;
                    return entry;
                }
            }
        }
        return 0;
    }
};

// TODO: clean up, give variables real names
extern "C" int fn_800607C8(EcMgr* self, u32 key) {
    Entry* entry = self->find(key);
    return !entry ? 0 : entry->model;
}
}

namespace jj_80060858 {
typedef unsigned long u32;

struct Entry {
    char pad[0x48];
    int model;
    char pad4C[0x30];
    u32 key;
    u32 tail;
};

extern "C" Entry* lbl_805A0164;

class EcMgr {
public:
    char pad[0x60];
    Entry* entries;
    char pad64[8];
    int active;
    u32 first;
    u32 last;

    Entry* find(u32 key) {
        if (key && active) {
            Entry* entry = lbl_805A0164;
            if (entry && entry->key == key)
                return entry;

            entry = &entries[first];
            for (u32 i = first; i <= last; ++i, ++entry) {
                if (entry->key == key) {
                    lbl_805A0164 = entry;
                    return entry;
                }
            }
        }
        return 0;
    }
};

// TODO: clean up, give variables real names
extern "C" int fn_80060858(EcMgr* self, u32 key) {
    Entry* entry = self->find(key);
    return !entry ? 0 : entry->model;
}
}

// TODO: clean up, give variables real names
namespace jj_80061160 {

struct Tbl1 { u32 v[134]; };
struct Tbl2 { const char* v[134]; };

struct Entry {
    u32 active;
    u8 pad04[4];
    void* p8;
    u8 pad0C[4];
    u32 id;
    u8 pad14[4];
};

struct Owner {
    u8 pad00[0x58];
    Entry* entries;
    u32 count;
    u8 pad60[0x21];
    u8 kind;
    u8 pad82[2];
    u32 slot[4];
};

static inline Entry* findEntry(Owner* self, u32 id) {
    for (u32 i = 0; i < self->count; i++) {
        if (self->entries[i].active && self->entries[i].id == id)
            return &self->entries[i];
    }
    return 0;
}

extern "C" {
extern "C" const Tbl1 lbl_80407198;
extern "C" const Tbl2 lbl_804073B0;
extern "C" void* g_GameGlobal;
u32 isJustGameFrame__10GameGlobalCFv(void* p);
void* GetResTex__Q34nw4r3g3d7ResFileCFPCc(void* a, const char* b);

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
void fn_80061160(Owner* self, u32 a1, s32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u8 a7, f32 f) {
    Tbl1 ids = lbl_80407198;
    Tbl2 names = lbl_804073B0;

    if (a2 >= 1) {
        u32 idx = a2 - 1;
        if (idx < 0x86) {
            Entry* found = findEntry(self, ids.v[idx]);
            if (found) {
                u32 sp10 = (u32)GetResTex__Q34nw4r3g3d7ResFileCFPCc(found->p8, names.v[idx]);
                u32* pSp10 = &sp10;
                if (sp10 != 0) {
                    u32 flag = 0;
                    if (a2 >= 0x55 && a2 <= 0x59) {
                        flag = 1;
                    } else if (a2 >= 0x5F && a2 <= 0x63) {
                        flag = 1;
                    } else if (a2 >= 0x69 && a2 <= 0x6D) {
                        flag = 1;
                    } else if (a2 >= 0x73 && a2 <= 0x77) {
                        flag = 1;
                    } else {
                        switch (a2) {
                        case 0xA:
                        case 0xB:
                        case 0x10:
                        case 0x1E:
                        case 0x1F:
                        case 0x20:
                        case 0x22:
                        case 0x23:
                        case 0x25:
                        case 0x28:
                        case 0x2B:
                        case 0x2E:
                        case 0x31:
                        case 0x34:
                        case 0x37:
                        case 0x3A:
                        case 0x3D:
                        case 0x40:
                        case 0x43:
                        case 0x46:
                        case 0x49:
                        case 0x4C:
                        case 0x4F:
                        case 0x7B:
                        case 0x82:
                            flag = 1;
                            break;
                        }
                    }
                    ((ecTraceMgr*)((u8*)self + 0x98))->start(a1, (u32)pSp10, a3, a4, a5, self->slot[self->kind], a6, a7, flag, f);
                    return;
                }
            }
        }
    }
    isJustGameFrame__10GameGlobalCFv(g_GameGlobal);
    ((ecTraceMgr*)((u8*)self + 0x98))->start(a1, a3, a4, a5, self->slot[self->kind], a6, a7, 0, f);
}
}
}

// TODO: clean up, give variables real names
namespace jj_8005F56C {
struct Entry {
    u8 pad[0x7C];
    s32 active;
    u8 group;
    u8 pad81[3];
};

struct Manager {
    u8 pad[0x60];
    Entry* entries;
    u8 pad64[8];
    s32 count;
    s32 first;
    s32 last;
    s32 freeIndex;
};

extern "C" u32 fn_80061944(Entry*, f32);

// TODO: clean up, give variables real names
extern "C" u8 fn_8005F56C(Manager* self, int group, u32* low, u32* high, f32 value) {
    u32 i;
    Entry* entry = self->entries + self->first;
    u8 next = 0;

    for (i = self->first; i <= self->last;) {
        if (entry->active) {
            if (!(!(group != (int)entry->group))) {
                if (group < (int)entry->group && !next)
                    next = entry->group;
            } else {
                if (fn_80061944(entry, value) == 1) {
                    self->count--;
                    if (self->freeIndex > i)
                        self->freeIndex = i;
                }
                if (*low > i)
                    *low = i;
                if (*high < i)
                    *high = i;
            }
        }
        ++i;
        ++entry;
    }
    return next;
}
}

namespace jj_8005EB68 {
struct Entry {
    int active;
    unsigned char pad04[0x0C];
    unsigned int id;
    unsigned int pad14;
};

struct Record {
    unsigned char pad00[0x30];
    Entry* entry;
    unsigned char pad34[0x48];
    int active;
    unsigned int pad80;
};

struct Owner {
    unsigned char pad00[0x58];
    Entry* entries;
    unsigned int count;
    Record* records;
    unsigned char pad64[8];
    int enabled;
    unsigned int first;
    unsigned int last;
};

extern "C" void end__12ecEffectWorkFbb(Record*, int, int);
extern "C" void release__10ecResourceFb(Entry*, int);

static inline Entry* findEntry(Owner* self, unsigned int id)
{
    for (unsigned int i = 0; i < self->count; ++i) {
        if (self->entries[i].active && self->entries[i].id == id)
            return &self->entries[i];
    }
    return 0;
}

// TODO: clean up, give variables real names
extern "C" void fn_8005EB68(Owner* self, unsigned int id)
{
    Entry* entry = findEntry(self, id);
    if (entry) {
        if (self->enabled) {
            Record* record;
            unsigned int i = self->first;
            record = &self->records[i];
            for (; i <= self->last; ++i, ++record) {
                if (record->active && record->entry->id == id)
                    end__12ecEffectWorkFbb(record, 1, 1);
            }
        }
        release__10ecResourceFb(entry, 0);
    }
}
}

namespace jj_80060A18 {

struct Entry {
    char pad[0x7C];
    u32 key;
    u32 tail;
};

extern "C" Entry* lbl_805A0164;

struct Manager {
    char pad[0x60];
    Entry* entries;
    char pad64[8];
    int active;
    u32 first;
    u32 last;

    Entry* find(u32 key) {
        if (key && active) {
            Entry* entry = lbl_805A0164;
            if (entry && entry->key == key)
                return entry;

            entry = &entries[first];
            for (u32 i = first; i <= last; ++i, ++entry) {
                if (entry->key == key) {
                    lbl_805A0164 = entry;
                    return entry;
                }
            }
        }
        return 0;
    }
};

struct Resource {
    char pad[0x14];
    int offset;

    void* data() {
        return offset ? (char*)this + offset : 0;
    }
};

extern "C" Resource* GetResTex__Q34nw4r3g3d7ResFileCFi(void*, void*);
extern "C" void change_mdl_tex__12ecEffectWorkFPCcPCcPQ34nw4r3g3d7ResFilei(Entry*, int, void*, void*, int);

// TODO: clean up, give variables real names
extern "C" void fn_80060A18(
    Manager* self, u32 key, int arg2, void* arg3, void* arg4, int arg5
) {
    Entry* entry = self->find(key);
    if (entry) {
        Resource* resource = GetResTex__Q34nw4r3g3d7ResFileCFi(arg4, arg3);
        change_mdl_tex__12ecEffectWorkFPCcPCcPQ34nw4r3g3d7ResFilei(entry, arg2, resource->data(), arg4, arg5);
    }
}
}

namespace jj_8005F08C {
struct Entry {
    int active;
    unsigned char pad04[0x0C];
    unsigned int id;
    unsigned int pad14;
};

struct Record {
    unsigned char pad00[0x30];
    Entry* entry;
    unsigned char pad34[0x48];
    int active;
    unsigned int pad80;
};

struct Owner {
    unsigned char pad00[0x58];
    Entry* entries;
    unsigned int count;
    Record* records;
    unsigned char pad64[8];
    int enabled;
    unsigned int first;
    unsigned int last;
};

extern "C" int searchResourceID__5ecMgrFPc(Owner*);
extern "C" void end__12ecEffectWorkFbb(Record*, int, int);
extern "C" void release__10ecResourceFb(Entry*, int);

static inline void findEntry(Owner* self, unsigned int id, Entry*& result)
{
    for (unsigned int i = 0; i < self->count; ++i) {
        if (self->entries[i].active && self->entries[i].id == id) {
            result = &self->entries[i];
            return;
        }
    }
    result = 0;
}

// TODO: clean up, give variables real names
extern "C" void fn_8005F08C(Owner* self)
{
    int id = searchResourceID__5ecMgrFPc(self);
    if (id < 0x137) {
        Record* record;
        Entry* entry;
        findEntry(self, id, entry);
        if (entry) {
            if (self->enabled) {
                unsigned int i = self->first;
                record = &self->records[i];
                for (; i <= self->last; ++i, ++record) {
                    if (record->active && record->entry->id == (unsigned int)id)
                        end__12ecEffectWorkFbb(record, 1, 1);
                }
            }
            release__10ecResourceFb(entry, 0);
        }
    }
}
}

namespace jj_800613B8 {

extern "C" unsigned char TYPE_NAME__Q34nw4r3g3d12ScnMdlSimple[0x18];
extern "C" unsigned char TYPE_NAME__Q34nw4r3g3d12ScnMdlExpand[0x18];
extern "C" void GetMtx__Q34nw4r3g3d6ScnObjCFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePQ34nw4r4math5MTX34(nw4r::g3d::ScnMdlSimple* self, u32 arg1, Matrix* arg2);
extern "C" void GetScnMtxPos__Q34nw4r3g3d12ScnMdlSimpleCFPQ34nw4r4math5MTX34Q44nw4r3g3d6ScnObj13ScnObjMtxTypeUl(const nw4r::g3d::ScnMdlSimple* self, Matrix* out, u32 type, u32 arg3);

class VtblProbe {
public:
    virtual bool f0(void* a, void* b);
};

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" void fn_800613B8(Matrix* arg0, nw4r::g3d::ScnMdlSimple* arg1, u32 arg2, Vec3f* arg3, Vec3f* arg4, Vec3f* arg5) {
    Matrix sp10(true);
    sp10.setSRT(*arg3, *arg4, *arg5);

    bool ok = false;
    if (arg1 != NULL) {
        void* spC = TYPE_NAME__Q34nw4r3g3d12ScnMdlSimple;
        if (((VtblProbe*)arg1)->f0(&spC, TYPE_NAME__Q34nw4r3g3d12ScnMdlSimple)) {
            ok = true;
        }
    }
    nw4r::g3d::ScnMdlSimple* sel = ok ? arg1 : NULL;
    if (sel != NULL) {
        GetScnMtxPos__Q34nw4r3g3d12ScnMdlSimpleCFPQ34nw4r4math5MTX34Q44nw4r3g3d6ScnObj13ScnObjMtxTypeUl(sel, arg0, 1, arg2);
    } else {
        bool ok2 = false;
        if (arg1 != NULL) {
            void* sp8 = TYPE_NAME__Q34nw4r3g3d12ScnMdlExpand;
            if (((VtblProbe*)arg1)->f0(&sp8, TYPE_NAME__Q34nw4r3g3d12ScnMdlExpand)) {
                ok2 = true;
            }
        }
        nw4r::g3d::ScnMdlSimple* sel2 = ok2 ? arg1 : NULL;
        if (sel2 != NULL) {
            GetScnMtxPos__Q34nw4r3g3d12ScnMdlSimpleCFPQ34nw4r4math5MTX34Q44nw4r3g3d6ScnObj13ScnObjMtxTypeUl(*(nw4r::g3d::ScnMdlSimple**)((char*)sel2 + 0xE8), arg0, 1, arg2);
        } else {
            GetMtx__Q34nw4r3g3d6ScnObjCFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePQ34nw4r4math5MTX34(arg1, 1, arg0);
        }
    }
    arg0->mul(&sp10, arg0);
}
}

#include <nw4r/g3d/g3d_obj.h>
#include <gf/gf_application.h>
// TODO: clean up, give variables real names
namespace jj_8005E6C8 {
extern "C" {
extern "C" char lbl_8059DAB0[6];
extern "C" char lbl_80453DB8[];
extern "C" s32 lbl_805A014C;
extern "C" s32 lbl_805A0150;
extern "C" s32 lbl_805A0154;
extern "C" s32 lbl_805A0158;
extern "C" s32 lbl_805A015C;
extern "C" s32 lbl_805A0160;
extern "C" s32 lbl_805A0164;
extern "C" void* g_gfSceneRoot;

void* __ct__6gfTaskFPCcQ26gfTask8Categoryiib(void* self, const char* name, int category, int a, int b, bool c);
void* __ct__10ecTraceMgrFv(void* self);
void fn_8001ABE4(unsigned long count);
void* __nwa__FUlQ25Heaps8HeapType(unsigned long size, int heap);
void* __construct_new_array(void* block, void (*ctor)(), void (*dtor)(), unsigned long size, int count);
void* getMEMAllocator__13gfHeapManagerFQ25Heaps8HeapType(int heap);
void* fn_801AB6CC(void* allocator, unsigned long a, unsigned long b);
void add__11gfSceneRootFQ211gfSceneRoot9LayerTypePQ34nw4r3g3d6ScnMdl(void* self, int layer, void* mdl);
void gfMemFill__FPvUcUl(void* p, unsigned char c, unsigned long n);
void __ct__10ecResourceFv();
void __dt__10ecResourceFv();
void __ct__12ecEffectWorkFv();
}

struct gfTaskFlags2C {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 flag2 : 1;
    u8 b6 : 1;
    u8 b7 : 1;
};

struct gfTask {
    char pad0[0x2C];
    gfTaskFlags2C unk2C;
    char pad2D[0xF];
    void* unk3C;
    s8 unk40;
    s8 unk41;
    s8 unk42;
    s8 unk43;
    s32 unk44;
    s32 unk48;
    void* unk4C;
    void* unk50;
    void* unk54;
    void* unk58;
    s32 unk5C;
    void* unk60;
    u32 unk64;
    u32 unk68;
    s32 unk6C;
    s32 unk70;
    s32 unk74;
    s32 unk78;
    s32 unk7C;
    s8 unk80;
    s8 unk81;
    char pad82[2];
    s32 unk84;
    char pad88[8];
    s32 unk90;
    s32 unk94;
    void* unk98;
};

extern "C" gfTask* __ct__5ecMgrFUlUlUl(gfTask* arg0, u32 arg1, u32 arg2, u32 arg3) {
    __ct__6gfTaskFPCcQ26gfTask8Categoryiib(arg0, lbl_8059DAB0, 0xE, 0xB, 7, true);
    arg0->unk3C = lbl_80453DB8;
    __ct__10ecTraceMgrFv(&arg0->unk98);
    fn_8001ABE4(arg2);
    arg0->unk60 = __construct_new_array(__nwa__FUlQ25Heaps8HeapType(arg1 * 0x84 + 0x10, 3), (void (*)())__ct__12ecEffectWorkFv, 0, 0x84, arg1);
    arg0->unk58 = __construct_new_array(__nwa__FUlQ25Heaps8HeapType(arg2 * 0x18 + 0x10, 3), (void (*)())__ct__10ecResourceFv, (void (*)())__dt__10ecResourceFv, 0x18, arg2);
    arg0->unk4C = fn_801AB6CC(getMEMAllocator__13gfHeapManagerFQ25Heaps8HeapType(2), 0, arg1);
    add__11gfSceneRootFQ211gfSceneRoot9LayerTypePQ34nw4r3g3d6ScnMdl(g_gfSceneRoot, 4, arg0->unk4C);
    arg0->unk50 = fn_801AB6CC(getMEMAllocator__13gfHeapManagerFQ25Heaps8HeapType(2), 0, arg1);
    add__11gfSceneRootFQ211gfSceneRoot9LayerTypePQ34nw4r3g3d6ScnMdl(g_gfSceneRoot, 7, arg0->unk50);
    arg0->unk54 = arg0->unk4C;
    gfMemFill__FPvUcUl(arg0->unk60, 0, (u32)arg1 * 0x84);
    arg0->unk64 = arg1;
    if (arg3 < arg1) {
        arg1 = arg3;
    }
    arg0->unk68 = arg1;
    arg0->unk5C = arg2;
    arg0->unk7C = 0;
    arg0->unk78 = 0;
    arg0->unk74 = 0;
    arg0->unk70 = 0;
    arg0->unk6C = 0;
    arg0->unk81 = 0;
    arg0->unk84 = 0;
    arg0->unk90 = 0;
    arg0->unk94 = 0;
    arg0->unk80 = 0;
    arg0->unk44 = 3;
    arg0->unk48 = 3;
    arg0->unk40 = 0;
    arg0->unk41 = 0;
    arg0->unk42 = 0;
    arg0->unk43 = 0;
    lbl_805A0160 = 0;
    lbl_805A015C = 0;
    lbl_805A0158 = 0;
    lbl_805A0154 = 0;
    lbl_805A0150 = 0;
    lbl_805A014C = 0;
    arg0->unk2C.flag2 = 0;
    lbl_805A0164 = 0;
    return arg0;
}
}

// TODO: clean up, give variables real names
namespace jj_8005E920 {

extern "C" {
extern "C" char lbl_80453DB8[];
void Destroy__Q34nw4r3g3d6G3dObjFv(nw4r::g3d::G3dObj* obj);
void __dla__FPv(void* p);
void __dl__FPv(void* p);
void __dt__10ecTraceMgrFv(ecTraceMgr* self, int flag);
void __dt__6gfTaskFv(void* self, int flag);
void fn_8001AC98();
void release__12ecEffectWorkFb(void* arg0, unsigned int arg1);
void __destroy_new_array(void* block, void (*destroy)(void*, int));
extern void __dt__10ecResourceFv(void*, int);
extern "C" void* g_ecMgr;
}

struct gfTask {
    char pad0[0x3C];
    void* unk3C;
    char pad40[0xC];
    nw4r::g3d::G3dObj* unk4C;
    nw4r::g3d::G3dObj* unk50;
    char pad54[4];
    void* unk58;
    char pad5C[4];
    void* unk60;
    u32 unk64;
    char pad68[4];
    s32 unk6C;
    char pad70[0x28];
};

extern "C" gfTask* fn_8005E920(gfTask* arg0, s32 arg1) {
    if (arg0 != 0) {
        arg0->unk3C = lbl_80453DB8;
        if (arg0->unk6C != 0) {
            u32 i = 0;
            char* cur = (char*)arg0->unk60;
            while (i <= arg0->unk64) {
                if (*(void**)(cur + 0x7C) != 0) {
                    release__12ecEffectWorkFb(cur, 1);
                    *(void**)(cur + 0x7C) = 0;
                }
                i++;
                cur += 0x84;
            }
        }
        arg0->unk6C = 0;
        Destroy__Q34nw4r3g3d6G3dObjFv(arg0->unk4C);
        arg0->unk4C = 0;
        Destroy__Q34nw4r3g3d6G3dObjFv(arg0->unk50);
        arg0->unk50 = 0;
        if (arg0->unk60 != 0) {
            if (arg0->unk60 != 0) {
                __dla__FPv((char*)arg0->unk60 - 0x10);
            }
            arg0->unk60 = 0;
        }
        if (arg0->unk58 != 0) {
            __destroy_new_array(arg0->unk58, __dt__10ecResourceFv);
            arg0->unk58 = 0;
        }
        fn_8001AC98();
        g_ecMgr = 0;
        __dt__10ecTraceMgrFv((ecTraceMgr*)((char*)arg0 + 0x98), -1);
        __dt__6gfTaskFv(arg0, 0);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}
}

// TODO: clean up, give variables real names
namespace jj_8005EA4C {
struct Entry {
    void* archive;
    char pad[12];
    u32 id;
    char pad2[4];
};
struct Manager {
    char pad[0x44];
    int heap;
    char pad2[0x10];
    Entry* entries;
    u32 count;
};
extern "C" {
extern "C" unsigned char lbl_80407060[];
void set_file_img__10ecResourceFPviUl(Entry*, void*, int, u32);
}
inline Entry* findEntry(Manager* self, u32 id) {
    for (u32 i = 0; i < self->count; i++) {
        if (self->entries[i].archive && self->entries[i].id == id)
            return &self->entries[i];
    }
    return 0;
}
extern "C" void fn_8005EA4C(Manager* self, u32 id, void* file, int size, int unused, int heap) {
    if (!findEntry(self, id) && lbl_80407060[id]) {
        u32 i;
        for (i = 0; i < self->count; i++) {
            if (!self->entries[i].archive)
                break;
        }
        if (i < self->count) {
            int oldHeap = self->heap;
            if (heap != 0xff)
                self->heap = heap;
            if (file)
                set_file_img__10ecResourceFPviUl(&self->entries[i], file, size, id);
            self->heap = oldHeap;
        }
    }
}
}

// TODO: clean up, give variables real names
namespace jj_8005F814 {

struct Data {
    char pad[4];
    u16 count;
};

struct Entry {
    int active;
    char pad[8];
    Data* data;
    u32 id;
    u32 pad14;
};

struct Record {
    char pad0[0x28];
    int priority;
    char pad2c[0x2a];
    u16 flags;
    u8 flags58;
    char pad59[0x23];
    int active;
    int pad80;
};

struct Owner {
    char pad0[0x43];
    bool mode; // HYPOTHESIS: a flag (passed unconverted to ecEffectWork::start as its last bool)
    char pad44[0xc];
    int value50;
    int value54;
    Entry* entries;
    u32 entryCount;
    Record* records;
    u32 capacity;
    u32 limit;
    u32 used;
    u32 first;
    u32 last;
    u32 next;
    u32 serial;
    u8 enabled;
    u8 index;
    char pad82[2];
    u32 masks[3];
    u32 expected;
    u32 mask;
};

extern "C" s32 lbl_805A014C;
extern "C" s32 lbl_805A0150;
extern "C" s32 lbl_805A0154;
extern "C" s32 lbl_805A0158;
extern "C" s32 lbl_805A015C;
extern "C" s32 lbl_805A0160;

extern "C" void end__12ecEffectWorkFbb(Record*, int, int);
extern "C" void set_mdl_texpat__12ecEffectWorkFUl(Record*, int);
extern "C" void fn_80064398(Entry*, int*, int*, int*, int*, int, int, int,
                            int, int, int, int, int);

static inline u32 dataCount(Data* data)
{
    return data == 0 ? 0U : (u32)data->count;
}

static inline u8* dataAt(Data* data, u32 index)
{
    return (u8*)data + index * 16;
}

static inline Entry* findEntry(Owner* self, u32 id)
{
    for (u32 i = 0; i < self->entryCount; ++i) {
        if (self->entries[i].active && self->entries[i].id == id)
            return &self->entries[i];
    }
    return 0;
}

extern "C" u32 setEffect__5ecMgrF4EfIDUlPC5Vec3fPC5Vec3fPC5Vec3f(Owner* self, int id, u32 key, int a, int b, int c)
{
    if (!id)
        return 0;

    Entry* entry;
    u32 index = (u16)id;
    entry = findEntry(self, key);
    if (!entry)
        return 0;

    if (!index || index >= dataCount(entry->data))
        return 0;

    Data* data = entry->data;
    if (self->used >= self->capacity)
        return 0;

    if ((((u8*)g_gfApplication)[0xee] & 1) &&
        (dataAt(data, index)[0x1c] & 0x80))
        return 0;

    if (self->used >= self->limit) {
        u8* dataFlags = (u8*)data + (u32)index * 16;
        u32 last = self->last;
        u32 i = self->first;
        Record* p = &self->records[i];
        int priority = 0;
        Record* best = 0;

        for (; i <= last; ++i, ++p) {
            if (p->active && (p->flags & 0x4000) &&
                !(p->flags58 & 0x10) && p->priority > priority) {
                best = p;
                priority = p->priority;
            }
        }

        if (!best) {
            if (dataFlags[0x1c] & 0x80)
                return 0;
        } else {
            end__12ecEffectWorkFbb(best, 1, 1);
        }
    }

    {
        u32 selectedMask = self->masks[self->index];
        u32 mask = self->mask;
        u32 expected = self->expected;
        if (expected != (selectedMask & mask))
            return 0;
    }

    u32 used = self->used;
    u32 next = self->next;
    u32 capacity = self->capacity;
    Record* record = &self->records[next];

    if (used == capacity - 1 || self->last < used) {
        self->last = used;
        self->next = self->used + 1;
    } else {
        u32 i = next + 1;
        Record* p = record + 1;
        for (; i < capacity; ++i, ++p) {
            if (!p->active)
                break;
        }
        if (i >= capacity)
            return 0;
        if (self->first > next)
            self->first = next;
        if (self->last < self->next)
            self->last = self->next;
        self->next = i;
    }

    self->used++;
    if (++self->serial == 0)
        self->serial++;

    int x4 = 0;
    int x3 = 0;
    int x2 = 0;
    int x1 = 0;

    fn_80064398(entry, &x3, &x2, self->mode ? &x1 : 0, &x4, index,
                self->value54, lbl_805A014C, lbl_805A0150, lbl_805A0154,
                lbl_805A0158, lbl_805A015C, lbl_805A0160);

    lbl_805A0160 = 0;
    lbl_805A015C = 0;
    lbl_805A0158 = 0;
    lbl_805A0154 = 0;
    lbl_805A0150 = 0;
    lbl_805A014C = 0;

    if (id == 0x14)
        x4 = -1;
    if (id > 0x1340000 && id < 0x1360002)
        x4 = -1;

    ((ecEffectWork*)record)->start(self->serial, self->masks[self->index], (ecResource*)entry, index,
                                   (const Vec3f*)a, (const Vec3f*)b, (const Vec3f*)c,
                                   (nw4r::g3d::ScnGroup*)self->value54, (nw4r::g3d::ScnMdl*)x3,
                                   (gfModelAnimation*)x2, (ecScnObjCallback*)x1, x4,
                                   self->value54 == self->value50, self->enabled != 0, self->mode);

    if (id > 0x1340000 && id < 0x1360002)
        set_mdl_texpat__12ecEffectWorkFUl(record, 0);

    return self->serial;
}
}

