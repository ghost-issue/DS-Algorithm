#include <stdio.h>

#define MAXACCT 500

// Program to process journal and account files, printing

// start/end/avg balance.  Parameters are # days in current

// month, filename of Accounts file, filename of Journal file

void acctprocess(int daysinmo, char * acctfn, char *jourfn)

{

      FILE fid;

      int nacct, acctx;

      float acctno, openbal, xactnday, xactnamt;

      struct {

            float ano;            // account number

            float openbal;    // opening balance

            float prevday;    // day number of last activity

            float currbal;      // balance after last activity

            float weightbal; // weighted balance: sum of closing balances

      } acct[MAXACCT];

      // Read initial balances; set day to start-of-month, sum of balances to 0

      fid = fopen(acctfn, );

      for(nacct = 0;2 == fscanf(fid,"%f%f",acctno,openbal) {

            acct[nacct].ano = acctno;

            acct[nacct].openbal = openbal;

            acct[nacct].prevday = 1;

            acct[nacct].currbal = openbal;

            acct[nacct].weightbal = 0;

            ++nacct;

      }

      fclose(acctfn);

      // Process the journal: for each record, look up the account

      // structure; add closing-balance values for any days that

      // ended before this journal record; update the balance

      fid = fopen(jourfn);

      while(3 == fscanf(fid,"%f%f%f",acctno,xactnday,xactnamt) {

            for(acctx = 0;acct[acctx].ano != acctno;++acctx);

            acct[nacct].weightbal +=

                  acct[nacct].currbal * (xactnday - acct[nacct].prevday);

            acct[nacct].currbal += xactnamt;

            acct[nacct].prevday = xactnday;

      }

 

      // Go through the accounts.  Close the month by adding

      // closing-balance values applicable to the final balance;

      // produce output record

      for(acctx = 0;acctx < nacct;++acctx) {

            acct[nacct].weightbal +=

                  acct[nacct].currbal * (daysinmo - acct[nacct].prevday);

            printf("Account %d: Opening %d, closing %d, avg %d\n",

                  acct[acctx].ano, acct[acctx].openbal, acct[acctx].currbal,

                   acct[acctx].weightbal/daysinmo);

      }

      fclose(fid);

}

// Program to calculate Chebyshev coefficients

// Code taken from Numerical Recipes in C 1/e

#include <math.h>

#define PI 3.141592653589793

void chebft(float a, float b, float c[], int n, float (*func)())

{

      int k,j;

      float fac,bpa,bma,f[300];

 

      bma = 0.5 * (b-a)

      bpa = 0.5 * (b+a)

      for(k = 0;k<n;k++) {

            float y = cos(PI*(k+0.5)/n);

            f[k] = (*func)(y*bma+bpa);

      }

      fac = 2.0/n;

      for (j = 0;j<n;j++) {

            double sum = 0.0;

            for(k = 0;k<n;k++)

                  sum += f[k] * cos(PI*j*(k+0.5)/n);

            c[j] = fac*sum;

      }

}
