#include <iostream>
using namespace std;




void shaker_dota2(int* nachalo, int* konec) {
    int* left = nachalo;
    int* right = konec;

    
    while (left < right) {

        for(int*p = left; p < right; p++)
        {

            
            if (*p > *(p+1)) {
            int temp = *p;
            *p = *(p+1);
            *(p+1) = temp;
            }
        

    }
    right--;




    for (int *p =right; p > left; p--) {
        if (*p < *(p-1)) {
            int temp = *p;
            *p = *(p-1);
            *(p-1) = temp;
        }
    
    }
    left++;
}





}



int main() {
    
int a[6] = {5, 1, 4, 2, 8, 3};

shaker_dota2(a, a + 6);


for(int i = 0; i < 6 ; i++) {
    cout << a[i] << " ";
}


return 0;

}



