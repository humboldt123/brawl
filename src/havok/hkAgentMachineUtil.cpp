// Havok translation unit hkAgentMachineUtil.o (main.dol 0x802FEA60-0x802FEDA0): memory statistics of the agent tracks.
#include <havok/hkAgent1nTrack.h>
#include <havok/hkAgentMachineUtil.h>
#include <havok/hkAgentNnMachine.h>
#include <havok/hkStatisticsCollector.h>

// A sector's bytes start with their used count; the entries follow at 0x10. An END entry closes the track.
void hkAgentMachineUtil::calc1nStatistics(const hkAgent1nTrack& track, hkStatisticsCollector* collector) {
    int i = 0;
    hkAgent1nSector* sector;
    hkAgentEntry* entry;
    hkAgentEntry* end;
    goto NEXT_SECTOR;
    for (;;) {
        do {
            switch (entry->unk0) {
            case HK_AGENT_STREAM_END:
                goto DONE;
            case HK_AGENT_STREAM_CALL_AGENT:
                collector->addChildObject("Agent", 8, (void*)entry->unk4);
                entry = hkAddByteOffset(entry, entry->unk3);
                break;
            case HK_AGENT_STREAM_NULL:
            case HK_AGENT_STREAM_CALL:
            case HK_AGENT_STREAM_CALL_FLIP:
            case HK_AGENT_STREAM_CALL_WITH_TIM:
            case HK_AGENT_STREAM_CALL_WITH_TIM_FLIP:
                entry = hkAddByteOffset(entry, entry->unk3);
                break;
            }
        } while (entry < end);
    NEXT_SECTOR:
        sector = (hkAgent1nSector*)track.m_sectors[i].m_sector;
        entry = sector->getBegin();
        end = sector->getEnd();
        collector->addArray("Sector", 8, sector, sector->m_bytesAllocated + 0x10, 0x200);
        i++;
    }
DONE:;
}

void hkAgentMachineUtil::calcNnStatistics(const hkAgentNnTrack& track, hkStatisticsCollector* collector) {
    int i;
    for (i = 0; i < track.m_sectors.m_size - 1; i++) {
        collector->addArray("Sector", 8, track.m_sectors[i], track.m_sectorSize, track.m_sectorSize);
    }
    if (i < track.m_sectors.m_size) {
        collector->addArray("Sector", 8, track.m_sectors[i], track.m_bytesUsedInLastSector, track.m_sectorSize);
    }
    for (int s = 0; s < track.m_sectors.m_size;) {
        hkAgentNnEntry* entry = (hkAgentNnEntry*)track.m_sectors[s];
        s++;
        hkAgentNnEntry* end = s == track.m_sectors.m_size ? hkAddByteOffset(entry, track.m_bytesUsedInLastSector)
                                                          : hkAddByteOffset(entry, track.m_sectorSize);
        while (entry < end) {
            // The NULL case keeps the jump table.
            switch (entry->m_streamCommand) {
            case HK_AGENT_STREAM_CALL_AGENT:
                collector->addChildObject("Agent", 8, entry->m_agent);
            case HK_AGENT_STREAM_CALL:
            case HK_AGENT_STREAM_CALL_WITH_TIM:
                collector->addChildObject("ContactMgr", 8, entry->m_contactMgr);
                break;
            case HK_AGENT_STREAM_NULL:
                break;
            }
            entry = hkAddByteOffset(entry, entry->m_size);
        }
    }
}

void hkAgentMachineUtil::calcNnStatisticsContactMgrsOnly(const hkAgentNnTrack& track,
                                                         hkStatisticsCollector* collector) {
    for (int s = 0; s < track.m_sectors.m_size;) {
        hkAgentNnEntry* entry = (hkAgentNnEntry*)track.m_sectors[s];
        s++;
        hkAgentNnEntry* end = s == track.m_sectors.m_size ? hkAddByteOffset(entry, track.m_bytesUsedInLastSector)
                                                          : hkAddByteOffset(entry, track.m_sectorSize);
        while (entry < end) {
            switch (entry->m_streamCommand) {
            case HK_AGENT_STREAM_CALL:
            case HK_AGENT_STREAM_CALL_WITH_TIM:
            case HK_AGENT_STREAM_CALL_AGENT:
                collector->addChildObject("ContactMgr", 8, entry->m_contactMgr);
                break;
            case HK_AGENT_STREAM_NULL:
                break;
            }
            entry = hkAddByteOffset(entry, entry->m_size);
        }
    }
}
