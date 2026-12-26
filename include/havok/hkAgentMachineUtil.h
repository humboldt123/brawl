#pragma once

struct hkAgent1nTrack;
struct hkAgentNnTrack;
struct hkStatisticsCollector;

// Memory statistics of the agent tracks (map: hkAgentMachineUtil.o). HYPOTHESIS: the parameter names.
namespace hkAgentMachineUtil {
// The sectors of a 1-n track and its child agents.
void calc1nStatistics(const hkAgent1nTrack& track, hkStatisticsCollector* collector);
// The sectors of an island's track, then each entry's agent and contact manager.
void calcNnStatistics(const hkAgentNnTrack& track, hkStatisticsCollector* collector);
// Only the contact managers of an island's track.
void calcNnStatisticsContactMgrsOnly(const hkAgentNnTrack& track, hkStatisticsCollector* collector);
} // namespace hkAgentMachineUtil
