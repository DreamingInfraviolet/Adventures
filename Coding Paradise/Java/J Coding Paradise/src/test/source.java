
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

int count=0;

long lower = (long) Math.round (Math.sqrt (a));

while (true)
{
long powerful = lower*lower;
lower++;

if (powerful >= a)
{
if (powerful <= b)
{
count ++;
}
else break;
}

}
System.out.println(count);

}

}
}


