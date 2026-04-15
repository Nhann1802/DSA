/*
Final DSA Revision
3 sorting algorithms With O(N LogN) average case ( Quick sort: worst cases will be O(N^2) )
*/

#include <iostream>
#include <vector>
using namespace std;

void display(const vector<int>& arr ) {
    for ( auto &x: arr){
        cout << x << " ";
    }
    cout << endl;
}

// Merge Sort:
void Merge(vector<int> &arr, vector<int> &aux, int l, int m, int r){
    int i,j,k;
    for ( i=l; i<=r; i++ ) aux[i] = arr[i];
    
    i = l, j = m + 1, k = l;
    while ( i<=m && j<=r ) {
        if ( aux[i] <= aux[j] ) arr[k++] = aux[i++];
        else arr[k++] = aux[j++];
    }
    while ( i<=m ) arr[k++] = aux[i++];
    while ( j<=r ) arr[k++] = aux[j++];
}

void MergeSort(vector<int> &arr, vector<int> &aux, int l, int r) {
    if ( l>=r ) return;
    int m = (l+r)/2;
    MergeSort(arr,aux,l,m);
    MergeSort(arr,aux,m+1,r);
    Merge(arr,aux,l,m,r);
}

void MergeSort(vector<int> &arr) {
    vector<int> aux(arr.size());
    MergeSort(arr,aux,0,aux.size()-1);
}

// Heap Sort:
void heapify(vector<int>& arr, int i, int n){
    int largest = i;
    int l = 2*i + 1;
    int r = 2*i + 2;
    if ( l < n && arr[l] > arr[largest] ) largest = l;
    if ( r < n && arr[r] > arr[largest] ) largest = r;
    if ( largest != i ){
        swap(arr[largest],arr[i]);
        heapify(arr,largest,n);
    } 
}

void Heapsort(vector<int> &arr, int n){
    if (arr.empty()) return;
    
    for (int i=n/2 -1; i>=0; i--){
        heapify(arr,i,n);
    }
    
    while ( n > 0 ) {
        swap(arr[0],arr[n-1]);
        heapify(arr,0,n-1);
        n--;
    }
}

// Quick Sort
int partition(vector<int> &arr, int l, int r){
    int i = l-1;
    int j = l;
    while (j<r){
        if ( arr[j] <= arr[r] ) {
            i++;
            swap(arr[i],arr[j]);
        }
        j++;
    }
    i++;
    swap(arr[i],arr[r]);
    return i;
}

void QuickSort(vector<int> &arr, int l, int r){ 
    if ( l >= r ) return;
    int i = partition(arr,l,r);
    QuickSort(arr,l,i-1);
    QuickSort(arr,i+1,r);
}

void QuickSort(vector<int> &arr){ 
    QuickSort(arr,0,arr.size()-1);
}

int main() {
    vector<int> arr = {5,1,4,2,7,10,9,6};
    // MergeSort(arr);
    // Heapsort(arr,arr.size());
    QuickSort(arr);
    display(arr);
    return 0;
}