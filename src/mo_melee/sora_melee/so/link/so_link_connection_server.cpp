#define SO_LINK_MODULE_IMPL_FULL
#include <so/link/so_link_connection_server.h>
#include <so/link/so_link_module_impl.h>
#include <so/stageobject.h>
#include <types.h>

soLinkModuleImpl* soLinkNode::getLinkModule() {
    return m_linkModule;
}

void soLinkConnection::reset() {
    m_node.m_taskId = 0;
    m_node.m_linkModule = NULL;
    m_node.m_connection = this;
    m_parent.m_taskId = 0;
    m_parent.m_linkModule = NULL;
    m_parent.m_connection = this;
    m_isLinked = false;
    m_attribute = 0;
}

soLinkConnectionServer::~soLinkConnectionServer() { }

void soLinkConnectionServer::entry(utListNode* node) {
    if (m_modules.isExistNode(node) == -1) {
        m_modules.addTail(node);
    }
}

void soLinkConnectionServer::exit(utListNode* node) {
    if (m_modules.isExistNode(node) != -1) {
        m_modules.remove(node);
    }
}

soLinkConnectionServer g_soLinkConnectionServer;

// HYPOTHESIS: the entries of the server list are the m_serverNode of the modules, followed by the module itself.
struct soLinkServerEntry : utListNode {
    soLinkModuleImpl* m_module;
};

bool soLinkConnectionServer::link(soLinkModuleImpl* child, int taskId, soLinkConnection* connection) {
    soLinkModuleImpl* parent;
    utListNode* node = m_modules.getNode(0);
    while (node != NULL) {
        if (static_cast<u32>(taskId) == static_cast<soLinkServerEntry*>(node)->m_module->getOwner()->getTaskId()) {
            parent = static_cast<soLinkServerEntry*>(node)->m_module;
            goto done;
        }
        node = node->m_next;
    }
    parent = NULL;
done:
    if (parent != NULL) {
        connection->m_node.m_taskId = child->getOwner()->getTaskId();
        connection->m_node.m_linkModule = child;
        connection->m_parent.m_taskId = taskId;
        connection->m_parent.m_linkModule = parent;
        connection->m_isLinked = true;
        child->m_parents.addTail(&connection->m_parent);
        parent->m_nodes.addTail(&connection->m_node);
        u32 id = connection->m_id;
        soLinkEventArgs linked(0x3B);
        parent->onNotifyEvent(child, &linked, id);
        return true;
    }
    return false;
}

void soLinkConnectionServer::disconnect(soLinkConnection* connection) {
    soLinkModuleImpl* child = connection->m_node.getLinkModule();
    soLinkModuleImpl* parent = connection->m_parent.getLinkModule();
    child->onUnlink(connection->m_id);
    child->m_parents.remove(&connection->m_parent);
    parent->m_nodes.remove(&connection->m_node);
    connection->reset();
    u32 id = connection->m_id;
    soLinkEventArgs unlinked(0x3D);
    child->onNotifyEvent(parent, &unlinked, id);
    id = connection->m_id;
    soLinkEventArgs unlinkedParent(0x3C);
    parent->onNotifyEvent(child, &unlinkedParent, id);
}

void soLinkConnectionServer::disconnectAll(soLinkModuleImpl* linkModule) {
    while (linkModule->m_parents.m_length != 0) {
        disconnect(static_cast<soLinkNode*>(linkModule->m_parents.getNode(0))->m_connection);
    }
}

// Cuts the connections of a child whose parent end is the given module.
inline void soLinkConnectionServer::disconnectParent(soLinkNode* child, soLinkModuleImpl* parent) {
    u32 taskId = parent->getOwner()->m_taskId;
    soLinkNode* node = static_cast<soLinkNode*>(child->m_linkModule->m_parents.getNode(0));
    while (node != NULL) {
        if (node->m_connection->m_parent.m_taskId == taskId) {
            disconnect(node->m_connection);
        }
        node = static_cast<soLinkNode*>(node->m_next);
    }
}

void soLinkConnectionServer::disconnectNodeAll(soLinkModuleImpl* linkModule) {
    while (linkModule->m_nodes.m_length != 0) {
        disconnectParent(static_cast<soLinkNode*>(linkModule->m_nodes.getNode(0)), linkModule);
    }
}
