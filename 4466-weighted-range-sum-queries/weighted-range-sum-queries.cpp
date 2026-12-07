class SegmentTree1{
    vector<long long> tree;
    int n;

    public:
        SegmentTree1(vector<int>& arr){
            n = arr.size();
            tree.resize(4 * n);
            build(0, 0, n - 1, arr);
        }

        void build(int node, int start, int end, vector<int>& arr){
            if(start == end){
                tree[node] = 1LL * start * arr[start];
                return ;
            }

            int mid = start + (end - start) / 2;
            build(2 * node + 1, start, mid, arr);
            build(2 * node + 2, mid + 1, end, arr);

            tree[node] = tree[2 * node + 1] + tree[2 * node + 2];
        }

        void update(int node, int start, int end, int index, int value){
            if(start == end){
                tree[node] = 1LL * index * value;
                return ;
            }

            int mid = start + (end - start) / 2;

            if(index <= mid){
                update(2 * node + 1, start, mid, index, value);
            }
            else{
                update(2 * node + 2, mid + 1, end, index, value);
            }

            tree[node] = tree[2 * node + 1] + tree[2 * node + 2];
        }

        long long query(int node, int start, int end, int l, int r){
            if(start > r || end < l){
                return 0;
            }

            if(start >= l && end <= r){
                return tree[node];
            }

            int mid = start + (end - start) / 2;

            long long left = query(2 * node + 1, start, mid, l, r);
            long long right = query(2 * node + 2, mid + 1, end, l, r);

            return left + right;
        }

        void update(int index, int value) {
            update(0, 0, n - 1, index, value);
        }

        long long query(int l, int r) {
            return query(0, 0, n - 1, l, r);
        }
};

class SegmentTree2{
    vector<long long> tree;
    int n;

    public:
        SegmentTree2(vector<int>& arr){
            n = arr.size();
            tree.resize(4 * n);
            build(0, 0, n - 1, arr);
        }

        void build(int node, int start, int end, vector<int>& arr){
            if(start == end){
                tree[node] = arr[start];
                return ;
            }

            int mid = start + (end - start) / 2;
            build(2 * node + 1, start, mid, arr);
            build(2 * node + 2, mid + 1, end, arr);

            tree[node] = tree[2 * node + 1] + tree[2 * node + 2];
        }

        void update(int node, int start, int end, int index, int value){
            if(start == end){
                tree[node] = value;
                return ;
            }

            int mid = start + (end - start) / 2;

            if(index <= mid){
                update(2 * node + 1, start, mid, index, value);
            }
            else{
                update(2 * node + 2, mid + 1, end, index, value);
            }

            tree[node] = tree[2 * node + 1] + tree[2 * node + 2];
        }

        long long query(int node, int start, int end, int l, int r){
            if(start > r || end < l){
                return 0;
            }

            if(start >= l && end <= r){
                return tree[node];
            }

            int mid = start + (end - start) / 2;

            long long left = query(2 * node + 1, start, mid, l, r);
            long long right = query(2 * node + 2, mid + 1, end, l, r);

            return left + right;
        }

        void update(int index, int value) {
            update(0, 0, n - 1, index, value);
        }

        long long query(int l, int r) {
            return query(0, 0, n - 1, l, r);
        }
};

class Solution {
public:
    vector<long long> rangeWeightedSum(vector<int>& nums, vector<vector<int>>& queries) {
        SegmentTree1 st1(nums);
        SegmentTree2 st2(nums);
        vector<long long> ans;

        for(int i = 0; i < queries.size(); i++){
            if(queries[i][0] == 1){
                st1.update(queries[i][1], queries[i][2]);
                st2.update(queries[i][1], queries[i][2]);
            }
            else{
                long long first = st1.query(queries[i][1], queries[i][2]);
                long long second = 1LL * (queries[i][1] - 1) * st2.query(queries[i][1], queries[i][2]);

                ans.push_back(first - second);
            }
        }

        return ans;
    }
};