#include<stdio.h>
#include<stdlib.h>

#define ERR 0.0000000001 //This is the tolerance to compare with instead of comparing to 0 because of floating-point calculations.

int n;

typedef struct{
    float re;
    float im;
} comp;

float fabs(float a);
void swap(int i, int j, comp a[n][n+1]);
void disp(comp a[n][n+1]);
comp prod(comp x, comp y);
comp sprod(float a, comp x);
comp addi(comp x, comp y);
comp sub(comp x, comp y);
comp inv(comp x);


int main() {
    int i, j, k, l;
    char ans = 'y';

    system("clear");
    printf("\nProvide the number of equations: ");
    scanf("%d", &n);

    comp A[n][n], B[n];

    printf("\nWrite the coefficients of your system (a+bi):\n");
    for(i=0; i<n; i++){
        for(j=0; j<n; j++){

            scanf("%f%fi", &A[i][j].re, &A[i][j].im);
        }
    }

    do{
        //Displays the matrix
        system("clear");
        printf("\nThis is your matrix:\n");
        for(i=0; i<n; i++){
            for(j=0; j<n; j++){
                if(A[i][j].im>=0)printf("%8.2f+%.2fi", A[i][j].re, A[i][j].im);
                else printf("%8.2f-%.2fi", A[i][j].re, -A[i][j].im);
                
            }
            printf("\n");
        }

        //Checks if the matrix is correct
        printf("\nIs this correct(Y/N)? ");
        scanf(" %c", &ans);
        if(ans=='y' || ans=='Y') break;

        //Change the value if needed
        system("clear");
        printf("\nWhat position do you want to modify(i,j)?\n");
        scanf("%d,%d", &i, &j);
        i--;j--;
        printf("\nWrite the new cofficient(a+bi): ");
        scanf("%f%fi", &A[i][j].re, &A[i][j].im);
    }while(true);

    system("clear");
    printf("\nProvide the vertical matrix with the free terms(a+bi):\n");
    for(i=0; i<n; i++){
        scanf("%f%fi", &B[i].re, &B[i].im);
    }

    do{
        //Displays the matrix
        system("clear");
        printf("\nThis is your matrix:\n");
        for(i=0; i<n; i++){
            if(B[i].im>=0)printf("%3.2f+%.2fi\n", B[i].re, B[i].im);
            else printf("%3.2f-%.2fi\n", B[i].re, -B[i].im);
        }

        //Checks if the matrix is correct
        printf("\nIs this correct(Y/N)? ");
        scanf(" %c", &ans);
        if(ans=='y' || ans=='Y') break;

        //Change the value if needed
        system("clear");
        printf("\nWhat position do you want to modify(i)?\n");
        scanf("%d", &i);
        i--;
        printf("\nWrite the new cofficient(a+bi): ");
        scanf("%f%fi", &B[i].re, &B[i].im);
    }while(true);
    system("clear");
    
    //The associated matrix of the system is build
    comp E[n][n+1];

    for(i=0; i<n; i++){
        for(j=0; j<n; j++){
            E[i][j] = A[i][j];
        }
        E[i][n] = B[i];
    }

    //Prints the extended matrix
    printf("This is your extended matrix:\n");
    disp(E);
    printf("\n");

    comp a;
    //Finding the pivots
    for(i=0; i<n-1; i++){
        k=i;
        while(fabs(E[k][i].re) < ERR && fabs(E[k][i].im) < ERR){
            k++;
            //Terminates the program
            if(k==n){
                system("clear");
                printf("An error has occured!");
                abort();
            }
        }
        if(k!=i) swap(i, k, E);

        //Making 0 under the pivot
        for(l=i+1; l<n; l++){
            a=prod(E[l][i], inv(E[i][i]));
            for(j=i; j<=n; j++){
                E[l][j]=sub(E[l][j], prod(E[i][j],a));
            }
        }
    }

    //Displays the upper triangular matrix associated with the initial system
    printf("\nThis is upper triangular matrix associated with the system:\n");
    disp(E);

    //Making E=[I_n|S], where I_n is the identity matrix and S is the solution of the system
    for(i=n-1; i>=0; i--){
        E[i][n]=prod(E[i][n], inv(E[i][i]));
        E[i][i].re=1;
        E[i][i].im=0;
        for(l=i-1; l>=0; l--){
            E[l][n]=sub(E[l][n], prod(E[l][i], E[i][n]));
            E[l][i].re=0;
            E[l][i].im=0;
        }
    }

    //Displays the solution of the system
    printf("\nThe solutions for your system are:\n");
    for(i=0; i<n; i++){
        if(E[i][n].im>=0) printf("x_%d = %8.2f + %.2fi\n", i+1, E[i][n].re, E[i][n].im);
        else printf("x_%d = %8.2f - %.2fi\n", i+1, E[i][n].re, -E[i][n].im);
        
    }


    return 1;
}





//********** Functions **********

float fabs(float a){
    if(a>=0)return a;
    else return -a;
}

void swap(int i, int j, comp a[n][n+1]){
    int k;
    comp c;
    for(k=0; k<=n; k++){
        c=a[i][k];
        a[i][k]=a[j][k];
        a[j][k]=c;
    }
}

void disp(comp a[n][n+1]){
    int i, j;
    for(i=0; i<n; i++){
        for(j=0; j<=n; j++){
            if(j<n){
                if(a[i][j].im>=0)printf("%9.2f + %.2fi", a[i][j].re, a[i][j].im);
                else printf("%9.2f - %.2fi", a[i][j].re, -a[i][j].im);
            }
            else {
                if(a[i][j].im>=0)printf("  |   %4.2f + %.2fi", a[i][j].re, a[i][j].im);
                else printf("   |   %4.2f - %.2fi", a[i][j].re, -a[i][j].im);
            }
        }
        printf("\n");
    }
}

comp prod(comp x, comp y){
    comp p;
    p.re = x.re*y.re - x.im*y.im;
    p.im = x.re*y.im + y.re*x.im;
    return p;
}

comp sprod(float a, comp x){
    x.re = a*x.re;
    x.im = a*x.im;
    return x;
}

comp inv(comp x){
    comp y;
    if(fabs(x.re) < ERR && fabs(x.im) < ERR) abort();
    y.re=x.re;
    y.im=-x.im;
    return sprod(1.0/(x.re*x.re + x.im*x.im), y);
}

comp addi(comp x, comp y){
    comp r;
    r.re = x.re + y.re;
    r.im = x.im + y.im;
    return r;
}

comp sub(comp x, comp y){
    comp r;
    r.re = x.re - y.re;
    r.im = x.im - y.im;
    return r;
}
