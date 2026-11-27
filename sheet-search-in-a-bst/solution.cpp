// #include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    long long val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(long long x = 0, TreeNode *l = nullptr, TreeNode *r = nullptr)
        : val(x), left(l), right(r) {}
};

TreeNode* buildLevelOrder(const vector<string>& tokens) {
    if (tokens.empty()) return nullptr;
    auto isNull = [](const string& s) {
        return s == "None" || s == "null" || s == "NULL" || s == "#";
    };
    if (isNull(tokens[0])) return nullptr;

    TreeNode* root = new TreeNode(stoll(tokens[0]));
    queue<TreeNode*> q;
    q.push(root);

    size_t i = 1;
    while (!q.empty() && i < tokens.size()) {
        TreeNode* curr = q.front();
        q.pop();

        if (i < tokens.size() && !isNull(tokens[i])) {
            curr->left = new TreeNode(stoll(tokens[i]));
            q.push(curr->left);
        }
        i++;

        if (i < tokens.size() && !isNull(tokens[i])) {
            curr->right = new TreeNode(stoll(tokens[i]));
            q.push(curr->right);
        }
        i++;
    }
    return root;
}

void printLevelOrder(TreeNode* root) {
    if (!root) {
        cout << "[]\n";
        return;
    }
    vector<string> out;
    queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        TreeNode* curr = q.front();
        q.pop();
        if (curr) {
            out.push_back(to_string(curr->val));
            q.push(curr->left);
            q.push(curr->right);
        } else {
            out.push_back("None");
        }
    }
    while (!out.empty() && out.back() == "None") {
        out.pop_back();
    }
    cout << "[";
    for (size_t i = 0; i < out.size(); i++) {
        if (i > 0) cout << ", ";
        cout << out[i];
    }
    cout << "]\n";
}

TreeNode* searchBst(TreeNode* root, long long val) {
    while (root != nullptr) {
        if (root->val == val) return root;
        root = (val < root->val) ? root->left : root->right;
    }
    return nullptr;
}

int main() {
    string line;
    if (!getline(cin, line)) return 0;

    for (char& ch : line) {
        if (ch == '[' || ch == ']' || ch == ',') ch = ' ';
    }

    stringstream ss(line);
    vector<string> tokens;
    string tok;
    while (ss >> tok) tokens.push_back(tok);

    long long val;
    if (!(cin >> val)) return 0;

    TreeNode* root = buildLevelOrder(tokens);
    TreeNode* ans = searchBst(root, val);
    printLevelOrder(ans);
    return 0;
}
