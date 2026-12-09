
class NumArray {
    int n;
    vector<int> nums;
    vector<int> tree;

    void build(int idx, int l, int r) {
        if (l == r) {
            tree[idx] = nums[l];
            return;
        }

        int mid = l + (r - l) / 2;

        build(2 * idx + 1, l, mid);
        build(2 * idx + 2, mid + 1, r);

        tree[idx] = tree[2 * idx + 1] +
                    tree[2 * idx + 2];
    }

    int solve(int idx, int tl, int tr,
              int ql, int qr) {

        // No overlap
        if (qr < tl || ql > tr)
            return 0;

        // Complete overlap
        if (ql <= tl && tr <= qr)
            return tree[idx];

        // Partial overlap
        int mid = tl + (tr - tl) / 2;

        int left = solve(2 * idx + 1, tl, mid, ql, qr);
        int right = solve(2 * idx + 2, mid + 1, tr, ql, qr);

        return left + right;
    }

    void helper(int node, int pos, int val,
                int tl, int tr) {

        if (tl == tr) {
            nums[pos] = val;
            tree[node] = val;
            return;
        }

        int mid = tl + (tr - tl) / 2;

        if (pos <= mid) {
            helper(2 * node + 1, pos, val, tl, mid);
        } else {
            helper(2 * node + 2, pos, val, mid + 1, tr);
        }

        tree[node] = tree[2 * node + 1] +
                     tree[2 * node + 2];
    }

public:
    NumArray(vector<int>& nums) {
        this->n = nums.size();
        this->nums = nums;

        tree.resize(4 * n);

        if (n > 0)
            build(0, 0, n - 1);
    }

    void update(int index, int val) {
        helper(0, index, val, 0, n - 1);
    }

    int sumRange(int left, int right) {
        return solve(0, 0, n - 1, left, right);
    }
};
