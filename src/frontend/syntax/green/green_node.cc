#include "green_node.h"

namespace vela::parse {
    // We have to use an iterative approach here because a recursive chain could possibly overflow.
    // (Though it's not very likely).
    void GreenNode::destroy(const GreenNode *root) {
        std::vector worklist{root};

        while (!worklist.empty()) {
            const GreenNode *node = worklist.back();
            worklist.pop_back();

            // This is fine.
            const_cast<GreenNode *>(node)->unlinkChildrenForRefCountedCollection(worklist);
            delete node;
        }
    }
} // namespace vela::parse