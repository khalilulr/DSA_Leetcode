class NumArray {
    vector<int>nums;
    int n;
    vector<int>tree;

    void build(int idx,int l,int r){
        if(l==r){
            tree[idx]=nums[l];
            return;
        }

        int mid = l + (r-l)/2;

        build(2*idx + 1, l,mid);
        build(2*idx+2,mid+1,r);

        tree[idx]=tree[2*idx + 1] + tree[2*idx +2];
    }

    void helpUpdate(int pos,int val,int idx,int l, int r){
        if(l==r){
            nums[idx]=val;
            tree[pos]=val;
            return;
        }

        int mid=l + (r-l)/2;
        if(idx > mid){
            helpUpdate(2*pos +2,val,idx,mid+1,r);
        }else helpUpdate(2*pos+1,val,idx,l,mid);

         tree[pos]=tree[2*pos + 1] + tree[2*pos +2];
    }

    int solve(int idx,int l,int r,int ql,int qr){
        if(qr< l || ql > r)
            return 0;

        if(ql<=l && r<=qr)
            return tree[idx];

        int mid=l + (r-l)/2;
        int left=solve(2*idx+1,l,mid,ql,qr);
        int right=solve(2*idx+2,mid+1,r,ql,qr);

        return left + right;
    }
public:
    NumArray(vector<int>& nums) {
        this->nums=nums;
        this->n=nums.size();
        this->tree=vector<int>(4*n);

        if(n>0)
            build(0,0,n-1);
    }
    
    void update(int index, int val) {
        helpUpdate(0,val,index,0,n-1);
    }
    
    int sumRange(int left, int right) {
        return solve(0,0,n-1,left,right);
    }
};

/**
 * Your NumArray object will be instantiated and called as such:
 * NumArray* obj = new NumArray(nums);
 * obj->update(index,val);
 * int param_2 = obj->sumRange(left,right);
 */