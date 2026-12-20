
package test;
public class source

{


public static void main (String args [])

{


java.util.Scanner scan = new java.util.Scanner (System.in);


int noTestCases = scan.nextInt();



for (int thisCase = 0; thisCase < noTestCases; ++ thisCase)

{

long a, b;

a = scan.nextLong();

b= scan.nextLong();




long c=0, d=0;

int e=0;


for (long i = a; i <= b; i++)

{c =(long)Math.round(Math.sqrt(i));


if((c*c)>=a && (c*c)<=b)// ensures the root is in range a to b - this is neccessary because of roundup

{

if(c!=d)
{

//System.out.println(c); // we don't need to print the root - this is just a check

d=c;// this with the if statement above prevents the same root being printed twice

e++;// counts the number of roots

}

}


}


System.out.println(e);

}

}

}


