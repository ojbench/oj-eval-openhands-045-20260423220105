#include <cstdio>
#include <iostream>

using namespace std;

const int MAXN = 500005;
const int HASH_SIZE = 1000003;

struct HashSet {
    int keys[HASH_SIZE];
    bool used[HASH_SIZE];
    
    HashSet() {
        for (int i = 0; i < HASH_SIZE; i++) {
            used[i] = false;
        }
    }
    
    int hash(int x) {
        return ((x % HASH_SIZE) + HASH_SIZE) % HASH_SIZE;
    }
    
    void insert(int x) {
        int h = hash(x);
        while (used[h] && keys[h] != x) {
            h = (h + 1) % HASH_SIZE;
        }
        keys[h] = x;
        used[h] = true;
    }
    
    void erase(int x) {
        int h = hash(x);
        while (used[h]) {
            if (keys[h] == x) {
                used[h] = false;
                return;
            }
            h = (h + 1) % HASH_SIZE;
        }
    }
    
    bool contains(int x) {
        int h = hash(x);
        while (used[h]) {
            if (keys[h] == x) {
                return true;
            }
            h = (h + 1) % HASH_SIZE;
        }
        return false;
    }
};

struct MinHeap {
    int arr[MAXN];
    int cnt;
    
    MinHeap() {
        cnt = 0;
    }
    
    void push(int x) {
        arr[++cnt] = x;
        int i = cnt;
        while (i > 1) {
            int j = i >> 1;
            if (arr[j] > arr[i]) {
                int tmp = arr[i];
                arr[i] = arr[j];
                arr[j] = tmp;
                i = j;
            } else {
                break;
            }
        }
    }
    
    int top() {
        return arr[1];
    }
    
    void pop() {
        arr[1] = arr[cnt--];
        int i = 1;
        while (true) {
            int left = i << 1;
            int right = (i << 1) | 1;
            int smallest = i;
            
            if (left <= cnt && arr[left] < arr[smallest]) {
                smallest = left;
            }
            if (right <= cnt && arr[right] < arr[smallest]) {
                smallest = right;
            }
            
            if (smallest != i) {
                int tmp = arr[i];
                arr[i] = arr[smallest];
                arr[smallest] = tmp;
                i = smallest;
            } else {
                break;
            }
        }
    }
    
    bool empty() {
        return cnt == 0;
    }
};

struct MaxHeap {
    int arr[MAXN];
    int cnt;
    
    MaxHeap() {
        cnt = 0;
    }
    
    void push(int x) {
        arr[++cnt] = x;
        int i = cnt;
        while (i > 1) {
            int j = i >> 1;
            if (arr[j] < arr[i]) {
                int tmp = arr[i];
                arr[i] = arr[j];
                arr[j] = tmp;
                i = j;
            } else {
                break;
            }
        }
    }
    
    int top() {
        return arr[1];
    }
    
    void pop() {
        arr[1] = arr[cnt--];
        int i = 1;
        while (true) {
            int left = i << 1;
            int right = (i << 1) | 1;
            int largest = i;
            
            if (left <= cnt && arr[left] > arr[largest]) {
                largest = left;
            }
            if (right <= cnt && arr[right] > arr[largest]) {
                largest = right;
            }
            
            if (largest != i) {
                int tmp = arr[i];
                arr[i] = arr[largest];
                arr[largest] = tmp;
                i = largest;
            } else {
                break;
            }
        }
    }
    
    bool empty() {
        return cnt == 0;
    }
};

HashSet deleted;
MinHeap upHeap;
MaxHeap downHeap;
int currentFloor = 0;
bool goingUp = true;

void addFloor(int x) {
    deleted.erase(x);
    if (x > currentFloor) {
        upHeap.push(x);
    } else {
        downHeap.push(x);
    }
}

void cancelFloor(int x) {
    deleted.insert(x);
}

void action() {
    if (goingUp) {
        while (!upHeap.empty() && (deleted.contains(upHeap.top()) || upHeap.top() <= currentFloor)) {
            upHeap.pop();
        }
        
        if (!upHeap.empty()) {
            currentFloor = upHeap.top();
            upHeap.pop();
        } else {
            goingUp = false;
            while (!downHeap.empty() && (deleted.contains(downHeap.top()) || downHeap.top() >= currentFloor)) {
                downHeap.pop();
            }
            if (!downHeap.empty()) {
                currentFloor = downHeap.top();
                downHeap.pop();
            }
        }
    } else {
        while (!downHeap.empty() && (deleted.contains(downHeap.top()) || downHeap.top() >= currentFloor)) {
            downHeap.pop();
        }
        
        if (!downHeap.empty()) {
            currentFloor = downHeap.top();
            downHeap.pop();
        } else {
            goingUp = true;
            while (!upHeap.empty() && (deleted.contains(upHeap.top()) || upHeap.top() <= currentFloor)) {
                upHeap.pop();
            }
            if (!upHeap.empty()) {
                currentFloor = upHeap.top();
                upHeap.pop();
            }
        }
    }
}

int main() {
    int n;
    scanf("%d", &n);
    
    for (int i = 0; i < n; i++) {
        char op[10];
        scanf("%s", op);
        
        if (op[0] == 'a' && op[1] == 'd') {
            int x;
            scanf("%d", &x);
            addFloor(x);
        } else if (op[0] == 'c') {
            int x;
            scanf("%d", &x);
            cancelFloor(x);
        } else if (op[0] == 'a' && op[1] == 'c') {
            action();
        } else if (op[0] == 'l') {
            printf("%d\n", currentFloor);
        }
    }
    
    return 0;
}
