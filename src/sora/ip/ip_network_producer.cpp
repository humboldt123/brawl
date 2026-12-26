#include <ip/ip_network_producer.h>
#include <nt/network.h>
#include <sr/sr_common.h>
#include <types.h>

static ipNetworkProducer* g_ipNetworkProducer;

ipNetworkProducer* ipNetworkProducer::getInstance() {
    if (!g_ipNetworkProducer) {
        g_ipNetworkProducer = new (Heaps::SystemFW) ipNetworkProducer;
    }
    return g_ipNetworkProducer;
}

void ipNetworkProducer::networkInCallback(const u16* p1) {
    if (!g_ipNetworkProducer) {
        g_ipNetworkProducer = new (Heaps::SystemFW) ipNetworkProducer(true);
    }
    g_ipNetworkProducer->push(*reinterpret_cast<const UnkIpNetworkMsg*>(p1));
}

UnkIpNetworkMsg* ipNetworkProducer::front() {
    return &m_data[m_index[0]];
}

void ipNetworkProducer::pop() {
    m_count--;
}

void ipNetworkProducer::clear() {
    m_count = 0;
    m_index[0] = 0xFF;
}
