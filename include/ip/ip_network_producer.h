#pragma once
// Local BrawlHeaders shadow: expose the existing queue count to the input switch.

#include <nt/network.h>
#include <types.h>

// TODO
struct UnkIpNetworkMsg {
    u16 unk0[8];
};

// This class has a 2-byte header followed by some record, likely encoding
// controller inputs
// TODO: relationship to ipPadStatus and/or ipPadButton?
class ipNetworkProducer {
    friend class stOperatorNetworkMelee;
    u8 m_count;
    u8 m_index[1]; // queue position -> slot in m_data, 0xFF when empty
    UnkIpNetworkMsg m_data[1];

public:
    u8 getCount() const { return m_count; }

    // Appends a record in the slot after the last used one (the ring holds one record).
    void push(const UnkIpNetworkMsg& msg) {
        u8 slot = 0;
        if (m_count) {
            slot = m_index[m_count - 1] + 1;
        }
        if (slot >= 1) {
            slot = 0;
        }
        m_index[m_count] = slot;
        m_data[slot] = msg;
        m_count++;
    }

    // Note: The 2nd constructor is a hack to satisfy 3 requirements for a
    // full match:
    // 1. getInstance does not inline ntSetConsumedDataCallback
    // 2. ntSetConsumedDataCallback is emitted after getInstance
    // 3. networkInCallback inlines ntSetConsumedDataCallback
    ipNetworkProducer() {
        void (*f)(NtShared::ntConsumedDataCallback_t) = NtShared::ntSetConsumedDataCallback;
        f(networkInCallback);
        clear();
    }

    ipNetworkProducer(bool hack) {
        NtShared::ntSetConsumedDataCallback(networkInCallback);
        clear();
    }

    static ipNetworkProducer* getInstance();
    static void networkInCallback(const u16*);
    UnkIpNetworkMsg* front();
    void pop();
    void clear();
};
// TODO size
