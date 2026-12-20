from numpy import *

def main():

    # Create two numbers
    a = 1 + 2j
    b = 2 + 3j

    # Add as cartesian coordinates
    print(a + b)

    # Figure out polar form
    print(str(a) + " -> exp(" + str(angle(a)) + "i) * " + str(abs(a)) + " -> " + str(exp(angle(a) * 1j) * abs(a)))

    # Add a real value
    print(a + 5)

    # Manipulate imaginary part
    print(conj(a))

    # Halve amplitude
    print(a/2)
    print(abs(a))
    print(abs(a/2))

if __name__=="__main__":
    main()