/*
 * superExperiment.c
 *
 * Experiment code from Appendix 9.3 of the minor thesis
 * "Design and implementation of a post-quantum cryptosystem"
 * (Malek Mhedhebi, Monash University, 2016).
 *
 * Kept as an archive: the code is unchanged apart from whitespace and
 * re-joining lines that wrapped in the PDF. Known issues are listed in
 * the repository README.
 *
 * Build: gcc superExperiment.c -o superExperiment -lm -lgmp
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <gmp.h>
#include <time.h>

FILE *coefa, *coefb;
mpz_t la, lb;
int super;

//Prototypes
void comb(mpz_t c, const mpz_t n, const mpz_t k);
void fact( mpz_t fact, const mpz_t n);
void super_construct(mpz_t p);
void prime_gen(mpz_t p, const long ea, const long eb);


int main(int argc, char *argv[]) {

    mpz_t p;
    int e1, e2;
    clock_t begin, end;
    double t;
    FILE *primes, *time, *ea, *eb;

    //Open the files where to save the data
    primes = fopen("primes.txt", "w");
    time = fopen("excetime.txt", "w");
    coefa = fopen("curveCoefa.txt", "w");
    coefb = fopen("curveCoefb.txt", "w");
    ea = fopen("ea.txt", "w");
    eb = fopen("eb.txt", "w");

    mpz_init_set_ui (la, 2);         // la = 2
    mpz_init_set_ui (lb, 3);         // lb = 3

    for (e1=1; e1 < 9; e1++ )
    {
        for (e2=1; e2 < 4; e2++)
        {
            printf("\ne1 = %d\n        e2 = %d\n", e1, e2);
            mpz_init(p);
            prime_gen(p, e1, e2);      // generate the prime p from e1 and e2

            begin = clock();

            super = 0; // HERE
            super_construct(p);     // Construct the super curve
            end = clock();
            t = (double)(end - begin) / CLOCKS_PER_SEC;
            printf("Time spent: %f****\n\n\n", t);

            if (super==1)     //HERE
            {
                fprintf(time, "%f\n", t); // save execution time to file time
                fprintf(ea,"%d\n",e1); // save to file ea
                fprintf(eb,"%d\n",e2); // save to file eb
                mpz_out_str(primes, 10, p);   // save to file primes
                fprintf(primes,"\n");
            }
            mpz_clear(p);
        }
    }

    //Closing the files
    fclose(primes);
    fclose(time);
    fclose(coefa);
    fclose(coefb);
    fclose(ea);
    fclose(eb);

    //Clearing la and lb
    mpz_clear(la);
    mpz_clear(lb);

    return 0;
}


/*    Function for generating the prime p in the form
            (ea^la)*(eb^lb)*f +- 1              */
void prime_gen(mpz_t p, const long ea, const long eb)
{
    mpz_t p1, p2, p3, p4, p5, p6, n, f;
    int plus, minus;
    gmp_randstate_t state;
    int seed;

    mpz_init_set_ui (n, 5); // n = 100

    mpz_init (p1);
    mpz_pow_ui (p1, la, ea);      // p1 = la^ea = 4

    mpz_init (p2);
    mpz_pow_ui (p2, lb, eb);        // p2 = lb^eb = 3

    mpz_init (p3);
    mpz_mul (p3, p1, p2);           // p3 = p1*p2 = 12

    mpz_clear(p1);
    mpz_clear(p2);

    plus=0;
    minus=0;

    while ( (plus != 2) && (minus != 2) )
    {
        mpz_init (f);
        gmp_randinit_default (state);
        seed = time(NULL);
        gmp_randseed_ui (state, seed);
        mpz_urandomm (f, state, n);    // Generate f random [0,n-1]

        mpz_init (p4);
        mpz_mul (p4, p3, f); // p4 = p3*f
        mpz_clear (f);

        mpz_init (p5);
        mpz_init (p6);
        mpz_add_ui (p5, p4, 1); // p5 = p1*p2*f + 1
        mpz_sub_ui (p6, p4, 1); // p6 = p1*p2*f - 1

        mpz_clear(p4);

        plus=mpz_probab_prime_p (p5, 25);     // is p5 prime ?
        minus=mpz_probab_prime_p (p6, 25);    // is p6 prime ?
    }

    if (plus ==2 )
    {
        gmp_printf("\n****the prime number is %Zd\n", p5);
        mpz_set(p, p5);   // p = p5
    }
    else
    {
        gmp_printf("\n****the prime number is %Zd\n", p6);
        mpz_set(p, p6);   // p = p6
    }

    mpz_clear(p5);
    mpz_clear(p6);
}


/*Constructing the Supersingular Curve based on the input prime p
                                                */
void super_construct(mpz_t p)
{
    mpz_t f,f3,s,d,d1,d2,a,a1,b,w,w1,w2,w3,n,k1,b1,tr,pa,c,two,four,five,zero,ten,m,max;
    mpf_t s2,f2;
    mpq_t q1,q2,q4,q5,q6,q7,q8;

    int k,t1,t2,t3,t4;

    clock_t beg, end, beg1, end1;
    double t, ta;

    //mpz_init_set_ui (p,991); // p=13
    mpz_init (s);
    mpz_sub_ui(s,p,1); // s=p-1

    mpz_init_set_ui(max, 100);      // Set the max for inner loop

    mpf_init (s2);
    mpf_set_z (s2,s); // s2=s and s2 is a float.

    mpf_init (f2);
    mpf_div_ui (f2, s2, 6); // f2 = s2/6
    mpf_floor (f2, f2); // f2 = floor (s2/6)

    mpf_clear(s2);

    mpz_init (f);
    mpz_set_f (f, f2); // f = f2= floor (s2/6)

    mpf_clear(f2);
    mpz_init (f3);
    mpz_add_ui (f3, f, 1); // f3 = f + 1

    mpz_init_set_ui (w, 0); // w = 0

    mpz_init_set_ui(two, 2); // two = 2
    mpz_init_set_ui(four, 4); // four = 2
    mpz_init_set_ui(zero, 0); // zero = 0
    mpz_init_set_ui(ten, 10); // ten = 0
    mpz_init_set_ui(five, 5); // five = 5

    mpq_init (q2);
    mpq_set_num (q2, s);
    mpq_set_den (q2, two); // q2 = s / 2
    mpq_canonicalize (q2);

    mpz_init (n);
    mpz_set_q (n, q2); // n = s/2

    mpq_init (q4);
    mpq_set_num (q4, s);
    mpq_set_den (q4, four); // q4 = s / 4
    mpq_canonicalize (q4);

    if ( mpz_congruent_ui_p (p, 1, 4) != 0 ) // p = 1 mod 4 ?
    {
        k=0;
    }
    else
    {
        k=1;
    }

    mpz_init_set_ui (a,1); // Set a = 1
    mpz_init (b);

    beg1 = clock();
    ta = 0;
    while ( (mpz_cmp (a, p) < 0) && (super==0) && (ta <= 100) ) // while a < p and timer <= 100
    {
        gmp_printf("        \na = %Zd", a);

        mpz_set_ui(b,1); // Set b = 1
        beg = clock();
        t = 0 ;
        while ( (mpz_cmp (b, p) < 0) && (super==0) && (t <= 20) ) // while b < p and timer <= 20
        {
            gmp_printf("      \nb = %Zd", b);
            mpz_init (d1);
            mpz_init (d2);
            mpz_mul (d1, b, b); // d1 = b^2
            mpz_mul_ui (d1, d1, 27); // d1 = 27*b^2
            mpz_mul (d2, a, a); // d2 = a^2
            mpz_mul (d2, d2, a); // d2 = a^3
            mpz_addmul_ui (d1, d2, 4); // d1 = 27*b^2 + 4*a^3

            if (mpz_congruent_p (d1, zero, p) == 0 ) // d1 != 0 mod p ?
            {
                mpz_init_set_ui (m, k); // m = k

                while ( mpz_cmp (m, f3) < 0 )   // While (m < f3)
                {
                    mpq_init(q5);
                    mpq_set_num (q5, m);
                    mpq_set_den (q5, two); // q5 = m/2
                    mpq_canonicalize (q5);
                    mpq_init (q6);
                    mpq_sub (q6, q4, q5); // q6 = s/4 - m/2
                    mpq_clear(q5);
                    mpq_canonicalize (q6);

                    /*Conversion from quotient to integer */

                    mpz_init (k1);
                    mpz_set_q (k1, q6); // k1 = s/4 - m/2
                    mpq_clear(q6);

                    mpz_init (w1);
                    comb (w1, n, k1); // w1 = comb (n,k1)

                    mpz_init (w2);
                    comb (w2, k1, m); // w2 = comb (k1, m)

                    mpz_init (w3);
                    mpz_mul (w3, w1, w2); // w3 = w1*w2
                    mpz_clear(k1);
                    mpz_clear(w1);
                    mpz_clear(w2);

                    mpq_init(q7);
                    mpz_init(tr);
                    mpz_mul_ui (tr, m, 3); // tr = 3*m
                    mpq_set_num (q7, tr);
                    mpq_set_den (q7, two); // q7 = 3*m/2
                    mpq_canonicalize (q7);
                    mpz_clear(tr);

                    mpq_init (q8);
                    mpq_sub (q8, q4, q7); // q8 = s/4 - 3*m/2
                    mpq_clear(q7);
                    mpz_init (pa);
                    mpz_set_q (pa, q8); // pa = q8
                    mpq_clear(q8);

                    mpz_init (a1);
                    mpz_powm (a1, a, pa, p);// a1 = a ^ (pa)
                    mpz_clear(pa);
                    mpz_init (b1);
                    mpz_powm (b1, b, m, p); // b1 = b^m mod p

                    mpz_init (c);
                    mpz_mul (c, a1, b1);     // c = a1*b1
                    mpz_clear(a1);
                    mpz_clear(b1);

                    mpz_addmul (w, w3, c);   // w = w + (w1*w2)*(a1*b1)

                    mpz_clear(w3);
                    mpz_clear(c);

                    mpz_add_ui (m, m, 2); // m = m+2
                }

                if (mpz_congruent_p (w, zero, p) != 0)   // w = 0 mod p
                {
                    gmp_printf("\nThe values of a and b that yield a super curve are %Zd %Zd\n\n",a,b);
                    super=1;
                    mpz_out_str(coefa, 10, a); // Write a to file coefa
                    fprintf(coefa,"\n");
                    mpz_out_str(coefb, 10, b); // Write b to file coefb
                    fprintf(coefb,"\n");
                }
                mpz_set_ui (w, 0);        // Set w = 0
            }

            mpz_clear(d1);
            mpz_clear(d2);

            mpz_add_ui (b, b, 1);   // b++
            end = clock();
            t = (double)(end - beg) / CLOCKS_PER_SEC; // Determine execution time t
        }

        if (t > 20)
        {
            printf("\nTimeout Inner loop: %f****\n\n\n", t);
        }

        mpz_add_ui (a, a, 1);          //a++

        end1 = clock();
        ta = (double)(end1 - beg1) / CLOCKS_PER_SEC; // Determine execution time ta
    }

    mpz_clear(a); // clearing a and b
    mpz_clear(b);

    //Clearing the mpz and mpq variables
    mpz_clear(w);
    mpz_clear(s);
    mpz_clear(f);
    mpz_clear(f3);
    mpz_clear(two);
    mpz_clear(four);
    mpz_clear(zero);
    mpz_clear(n);

    mpq_clear(q2);
    mpq_clear(q4);
}


void comb(mpz_t c, const mpz_t n, const mpz_t k)
// computes C (n,r)
{
    mpz_t f1, f2, f3, j, m;

    mpz_init (f1);
    fact (f1, n); // f1 = n!

    mpz_init (f2);
    fact (f2, k); // f2 = k!

    mpz_init (f3);
    mpz_init (j);
    mpz_sub (j, n, k); // j = n - k
    fact (f3, j) ; // f3 = j!

    mpz_init (m);
    mpz_mul (m, f2, f3); // m = f2 * f3
    mpz_cdiv_q (c, f1, m); // c = f1 / f2 * f3
}


void fact( mpz_t fact, const mpz_t n)
// Computes fact = n!
{
    mpz_t i;
    mpz_set_ui(fact, 1);
    for ( mpz_init_set_ui(i,1); mpz_cmp(i,n) <= 0; mpz_add_ui(i, i, 1) )
    {
        mpz_mul(fact, fact, i);
    }
}
