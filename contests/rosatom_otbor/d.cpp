#include <bits/stdc++.h>
using namespace std;
using ll = long long;

constexpr int MAX_PENDING_UPDATES = 4096;
constexpr int SMALL_STEP_LIMIT = 48;

struct Update {
    int node;
    int step;
    ll amount;
};

struct FlatTree {
    int nodeCount = 0;
    vector<int> preorderIndexOf;
    vector<int> depth;
    vector<int> parent;
    vector<int> subtreeEnd;
    vector<ll> value;
};

struct ChildLists {
    vector<int> offset;
    vector<int> items;
};

ChildLists buildChildLists(int nodeCount, const vector<int>& parentOf) {
    ChildLists children;
    children.offset.assign(nodeCount + 2, 0);
    children.items.resize(nodeCount);

    for (int node = 2; node <= nodeCount; node++) children.offset[parentOf[node]]++;

    int runningTotal = 0;
    for (int node = 1; node <= nodeCount + 1; node++) {
        int childCount = children.offset[node];
        children.offset[node] = runningTotal;
        runningTotal += childCount;
    }

    vector<int> nextFreeSlot(children.offset.begin(), children.offset.end());
    for (int node = 2; node <= nodeCount; node++) {
        children.items[nextFreeSlot[parentOf[node]]++] = node;
    }
    return children;
}

vector<int> computePreorder(int nodeCount, const ChildLists& children) {
    vector<int> preorder;
    preorder.reserve(nodeCount);

    vector<int> dfsStack = {1};
    while (!dfsStack.empty()) {
        int node = dfsStack.back();
        dfsStack.pop_back();
        preorder.push_back(node);
        for (int slot = children.offset[node]; slot < children.offset[node + 1]; slot++) {
            dfsStack.push_back(children.items[slot]);
        }
    }
    return preorder;
}

FlatTree flattenTree(int nodeCount,
                     const vector<ll>& originalValue,
                     const vector<int>& parentOf) {
    ChildLists children = buildChildLists(nodeCount, parentOf);
    vector<int> preorder = computePreorder(nodeCount, children);

    FlatTree tree;
    tree.nodeCount = nodeCount;
    tree.preorderIndexOf.resize(nodeCount + 1);
    tree.depth.assign(nodeCount, 0);
    tree.parent.assign(nodeCount, -1);
    tree.subtreeEnd.resize(nodeCount);
    tree.value.resize(nodeCount);

    for (int i = 0; i < nodeCount; i++) tree.preorderIndexOf[preorder[i]] = i;

    for (int i = 0; i < nodeCount; i++) {
        int originalId = preorder[i];
        tree.value[i] = originalValue[originalId];
        if (originalId != 1) {
            tree.parent[i] = tree.preorderIndexOf[parentOf[originalId]];
            tree.depth[i] = tree.depth[tree.parent[i]] + 1;
        }
    }

    vector<int> subtreeSize(nodeCount, 1);
    for (int i = nodeCount - 1; i > 0; i--) subtreeSize[tree.parent[i]] += subtreeSize[i];
    for (int i = 0; i < nodeCount; i++) tree.subtreeEnd[i] = i + subtreeSize[i];

    return tree;
}

class AncestorUpdateTree {
public:
    explicit AncestorUpdateTree(FlatTree flatTree)
        : tree(move(flatTree)),
          rootPath(tree.nodeCount + 1),
          kthAncestor(tree.nodeCount),
          addedAtNode(tree.nodeCount),
          carriedFromBelow(tree.nodeCount) {}

    void addUpdate(int originalNode, int step, ll amount) {
        pendingUpdates.push_back({tree.preorderIndexOf[originalNode], step, amount});
        if ((int)pendingUpdates.size() >= MAX_PENDING_UPDATES) flushPendingUpdates();
    }

    ll queryValue(int originalNode) const {
        int queryNode = tree.preorderIndexOf[originalNode];
        int subtreeEnd = tree.subtreeEnd[queryNode];

        ll result = tree.value[queryNode];
        for (const Update& update : pendingUpdates) {
            bool startsInSubtree = update.node >= queryNode && update.node < subtreeEnd;
            if (startsInSubtree &&
                (tree.depth[update.node] - tree.depth[queryNode]) % update.step == 0) {
                result += update.amount;
            }
        }
        return result;
    }

private:
    FlatTree tree;
    vector<Update> pendingUpdates;

    vector<int> rootPath;
    vector<int> kthAncestor;
    vector<ll> addedAtNode;
    vector<ll> carriedFromBelow;

    void flushPendingUpdates() {
        if (pendingUpdates.empty()) return;

        vector<Update> largeStepUpdates;
        vector<vector<Update>> smallStepUpdates(SMALL_STEP_LIMIT);
        for (const Update& update : pendingUpdates) {
            if (update.step >= SMALL_STEP_LIMIT) largeStepUpdates.push_back(update);
            else smallStepUpdates[update.step].push_back(update);
        }

        applyLargeStepUpdates(largeStepUpdates);
        for (int step = 1; step < SMALL_STEP_LIMIT; step++) {
            if (!smallStepUpdates[step].empty()) applySmallStepUpdates(step, smallStepUpdates[step]);
        }
        pendingUpdates.clear();
    }

    void applyLargeStepUpdates(vector<Update>& updates) {
        if (updates.empty()) return;

        sort(updates.begin(), updates.end(),
             [](const Update& a, const Update& b) { return a.node < b.node; });

        size_t nextUpdate = 0;
        for (int node = 0; node < tree.nodeCount && nextUpdate < updates.size(); node++) {
            rootPath[tree.depth[node]] = node;
            for (; nextUpdate < updates.size() && updates[nextUpdate].node == node; nextUpdate++) {
                const Update& update = updates[nextUpdate];
                for (int level = tree.depth[node]; level >= 0; level -= update.step) {
                    tree.value[rootPath[level]] += update.amount;
                }
            }
        }
    }

    void applySmallStepUpdates(int step, const vector<Update>& updates) {
        fill(addedAtNode.begin(), addedAtNode.end(), 0);
        fill(carriedFromBelow.begin(), carriedFromBelow.end(), 0);
        for (const Update& update : updates) addedAtNode[update.node] += update.amount;

        for (int node = 0; node < tree.nodeCount; node++) {
            rootPath[tree.depth[node]] = node;
            kthAncestor[node] = tree.depth[node] >= step ? rootPath[tree.depth[node] - step] : -1;
        }

        for (int node = tree.nodeCount - 1; node >= 0; node--) {
            ll received = addedAtNode[node] + carriedFromBelow[node];
            tree.value[node] += received;
            if (kthAncestor[node] >= 0) carriedFromBelow[kthAncestor[node]] += received;
        }
    }
};

int main() {
    int nodeCount;
    scanf("%d", &nodeCount);

    vector<ll> originalValue(nodeCount + 1);
    for (int node = 1; node <= nodeCount; node++) scanf("%lld", &originalValue[node]);

    vector<int> parentOf(nodeCount + 1, 0);
    for (int node = 2; node <= nodeCount; node++) scanf("%d", &parentOf[node]);

    AncestorUpdateTree solver(flattenTree(nodeCount, originalValue, parentOf));

    constexpr int QUERY_ADD = 1;

    int queryCount;
    scanf("%d", &queryCount);
    while (queryCount--) {
        int queryType;
        scanf("%d", &queryType);
        if (queryType == QUERY_ADD) {
            int node, step;
            ll amount;
            scanf("%d %d %lld", &node, &step, &amount);
            solver.addUpdate(node, step, amount);
        } else {
            int node;
            scanf("%d", &node);
            printf("%lld\n", solver.queryValue(node));
        }
    }
}
