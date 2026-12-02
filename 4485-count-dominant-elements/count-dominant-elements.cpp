class Solution {
public:
    double avg(int n1=0,int n2=0,int n3=0){
        int n=3;
        if(n3==0)
            n=2;
        return (double)(n1+n2+n3)/n;
    }
    int countDominantElements(vector<int>& nums) {
        int n=nums.size();
        if(n==1)
            return 1;

        int cnt=0;
        cnt=nums[0]>=nums[1]?cnt+1:cnt;
        cout<<avg(nums[0],nums[1]);
        for(int i=1;i<n-1;i++){
            cnt=nums[i]>=avg(nums[i-1],nums[i+1])?cnt+1:cnt;
        }

        cnt=nums[n-1]>=nums[n-2]?cnt+1:cnt;

        return cnt;
    }
};