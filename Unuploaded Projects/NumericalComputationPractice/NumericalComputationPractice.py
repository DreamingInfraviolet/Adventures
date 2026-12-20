import numpy as np
import matplotlib as plot
import math

def eopAddScaledRows(m, r0, r1, scalar):
    print("Adding row " + str(r0 + 1) + " with " + str(scalar) + " * row " + str(r1 + 1))
    m[r0] += scalar * m[r1]
    print(m)

def eopDivideScalar(m, r0, scalar):
    print("Dividing row " + str(r0 + 1) + " by scalar " + str(scalar))
    m[r0] /= scalar
    print(m)

def gaussianEliminationMyMethod():

    # Equation is:
    # 3x1 + 6x2 + 9x3 = 39
    # 2x1 + 5x2 - 2x3 = 3
    # x1 +  3x2 - x3  = 2

    # Solution is:
    # x1 = 2
    # x2 = 1
    # x3 = 3

    # Create augmented system
    m = np.array([[3.0, 6.0, 9.0, 39.0],
                  [2.0, 5.0, -2.0, 3.0],
                  [1.0, 3.0, -1.0, 2.0]])

    nrows = m.shape[0]
    ncols = m.shape[1]

    if ncols - 1 != nrows:
        print("Incorrect matrix size")
        return None

    # Get into row echelon form
    for i in range(0, nrows):
    
        # Divide pivot row by its leading number
        eopDivideScalar(m, i, m[i][i])

        # Get numbers below leading number equal to 0
        for j in range(i + 1, nrows):
            if m[j][i] != 0:
                eopAddScaledRows(m, j, i, -m[j][i])

    # Get into reduced row echelon form
    for iCol in range(1, ncols - 1):
        baseRow = iCol
        for iRow in range(0, baseRow):
            eopAddScaledRows(m, iRow, baseRow, -m[iRow][iCol])

    # Read off solution
    solution = m[:,-1]

    print("Solution")
    print(solution)

def gaussElimin(a, b):
    n = len(b)
    # Elimination Phase
    for k in range(0,n-1):
        for i in range(k+1,n):
            if a[i,k] != 0.0:
                lam = a [i,k]/a[k,k]
                a[i,k+1:n] = a[i,k+1:n] - lam*a[k,k+1:n]
                b[i] = b[i] - lam*b[k]
    # Back substitution
    for k in range(n-1,-1,-1):
        b[k] = (b[k] - np.dot(a[k,k+1:n],b[k+1:n]))/a[k,k]
    return b

def gaussEliminPP(a0, b):
    a = np.copy(a0)
    for i in range(0, a.shape[0]):
        # Sort the relevant rows by the leading number
        a[i:] = np.array(sorted(a[i:], key=lambda x: -x[0]))

    n = len(b)
    # Elimination Phase
    for k in range(0,n-1):
        for i in range(k+1,n):
            if a[i,k] != 0.0:
                lam = a [i,k]/a[k,k]
                a[i,k+1:n] = a[i,k+1:n] - lam*a[k,k+1:n]
                b[i] = b[i] - lam*b[k]
    # Back substitution
    for k in range(n-1,-1,-1):
        b[k] = (b[k] - np.dot(a[k,k+1:n],b[k+1:n]))/a[k,k]
    return b


def euclideanNorm(m):
    return np.sqrt(np.sum(m ** 2))

def rowSumNorm(m):
    # Sum the rows and get the max
    s = np.sum(np.abs(m), axis=1)
    return np.max(s)

def cond(m, norm=rowSumNorm):
    return norm(m) * norm(np.linalg.inv(m))

def extractTridiagonalVectors(m):
    # m = 
    # 1  2  0  0
    # 4  5  6  0
    # 0  7  8  9
    # 0  0  1  2
    
    # a = 2 6 9 0
    # d = 1 5 8 2
    # b = 0 4 7 1

    n = m.shape[0]
    a = np.zeros(n)
    d = np.zeros(n)
    b = np.zeros(n)

    for i in range(n):
        if i != 0:
            b[i] = m[i, i-1]
        if i != n-1:
            a[i] = m[i, i+1]
        d[i] = m[i, i]
    
    return (a, d, b)

def solveLU(l, u, b):
    # Mx=b
    # M = LU
    # (LU)x=b
    # L(Ux) = b
    # y = Ux
    # Ly = b
    # ... solve for y
    # Ux = y
    # ... solve x
    print("not implemented")
    

def solveTridiagonal(m, b):
    a, d, b = extractTridiagonalVectors(m)
    n = a.shape[0]

    # Lower diagonal of L (main diagonal is 1)
    bb = np.zeros(n)

    # Main diagonal of U (upper diagonal is a)
    dd = np.copy(d)

    for i in range(1, n):
        bb[i] = b[i] / float(dd[i-1])
        dd[i] = d[i] - bb[i] * a[i-1]

    bb = bb[1:]

    l = np.identity(n)
    u = np.identity(n)

    # Incorporate bb into L
    for i in range(n-1):
        l[i+1, i] = bb[i]
    
    # Incorporate dd into U
    for i in range(n):
        u[i, i] = dd[i]

    # Incorporate a into U
    for i in range(n-1):
        u[i, i+1] = a[i]
        
def diagonallyDominant(m):
    """
        A matrix is diagonally dominant if:
            each diagonal value >= sum of other values in row
    """
    
    m = np.abs(m)
    n = m.shape[0]
    
    for iRow in range(n):
        d = m[iRow, iRow]
        s = np.sum(m[iRow]) - d
        if d < s:
            return False
    return True

def evalPolynomial(x, coefficients):
    values = []
    for i in range(len(coefficients)):
        values.append(coefficients[i] * (x**(len(coefficients) - 1 - i)))
    return sum(values)

def differentiateAtPointO2(f, x, h=0.00001, m=None, mu=1.1e-16):
    if h == None:
        if m == None:
            raise "h and m can not be None: Set m to the maximum derivative magnitude"
        h = calculateBestDifferentiationHO2(mu, m)
    return (f(x+h) - f(x-h)) / (h * 2)

def interpolateVander(points):
    # Say we have points:
    # (1,2), (3,4), (4,5)
    # Degree is n-1, so: 2
    # Create 3 polynomials, each going through one of the points:
    # c0*1^2 + c1*1^1 + c2*1^0 = 2
    # c0*3^2 + c1*3^1 + c2*3^0 = 4
    # c0*4^2 + c1*4^1 + c2*4^0 = 5
    
    # So..:
    # | 1  1  1 |   |c0|   |2|
    # | 9  3  1 | * |c1| = |4|
    # | 16 4  1 |   |c2|   |5|
    #Solve to get coefficients.
    
    n = len(points)
    degree = n - 1
    
    m = np.identity(n)
    
    for iPoint in range(n):
        for iTerm in range(n):
            m[iPoint, iTerm] = points[iPoint][0] ** (degree - iTerm)
            
    b = np.zeros(n)
    for i in range(n):
        b[i] = points[i][1]
        
    coefficients = np.linalg.solve(m, b)
    
    strings = []
    for iCoefficient in range(n):
        c = coefficients[iCoefficient]
        strings.append(str(c) + "*(x^" + str(degree-iCoefficient) + ")")
        
    print(" + ".join(strings))
    

def interpolateNewton(points):
    # let p0 = interpolate(points)
    # let p1 = interpolate(points + point)
    # p1(x) = p0(x) + an1 * wn(x)
    # wn(x) = mult[i=0, i < n](x - x[i])
    # an1(x) = (f(xn1) - pn(xn1)) / (wn(xn1))
    pass

def estimateJacobian(f, xs):
    # Empty jacobian matrix
    jacobian = np.array([]).reshape(-1, len(xs))

    # Go through each function in list of functions
    for function in f:
        # Row for jacobian
        row = []

        # Go through each argument to f
        for iValue in range(len(xs)):
            # Generate function to find dv/df
            def diffFunc(x):
                ar = np.copy(xs)
                ar[iValue] = x
                return function(*ar)

            # Find derivative and add to row
            row.append(differentiateAtPointO2(diffFunc, xs[iValue])) 
        jacobian = np.vstack((jacobian, row))
    return jacobian        


def solveNonLinear(f, j, initialGuess, epsilon):

    def evalF(f, xs):
        return np.array([fn(*xs) for fn in f])

    def evalJ(j, xs):
        return np.array([[row[k](xs[k]) for k in range(len(xs))] for row in j])
            
    guess = initialGuess
    while True:
        fx = evalF(f, guess)
        
        # Are we there yet?
        if np.max(np.abs(fx)) < epsilon:
            return guess

        # Calculate gradient
        # J(x)*gradient = - f(x)
        jx = estimateJacobian(f, guess) if j is None else evalJ(j, guess)
        gradient = np.linalg.solve(jx, -fx)
        guess += gradient
        

def testNonLinearSolver():
    f = np.array([lambda x, y: 1.4*x-y-0.6, lambda x, y: x**2 - 1.6*x - y - 4.6])
    j = np.array([[lambda x: 1.4, lambda y: -1],
                        [lambda x: 2*x - 1.6, lambda y: -1]])
    res = solveNonLinear(f, j, np.array([5.0, 5.0]), 0.000000000000001)
    print(res)
    res = solveNonLinear(f, None, np.array([5.0, 5.0]), 0.000000000000001)
    print(res)
    

def calculateBestDifferentiationHO2(mu, m):
    return (48 * mu / m)**(1.0/4.0)

def solveDiscreteLog(y, g, p):
    # y = g^x % p
    # 1. Form the factor base S
    # 2. Try to writepowers of g as products of elements from the base
    #    Repeat until you have more equations than elements in S
    # 3. Take logs and use GE to find logs of elements in S
    # 4. Take y and keep multiply by powers of g until you can factor using only elements of S
    # 5. Take logs to find x
    # 6. If this doesn't work, add more elements to S and retry

    def genFactorBase(t):
        def isPrime(n):
            if n % 2 == 0 and n > 2: 
                return False
            return all(n % i for i in range(3, int(math.sqrt(n)) + 1, 2))
        res = []
        i = 2
        while len(res) < t:
            if isPrime(i):
                res.append(i)
            i = i + 1
        return res

    def primeFactorise(n, factors):
        factorsUsed = []
        minIFactor = 0

        while n > 1:
            factor = factors[minIFactor]
            if n % factor == 0:
                factorsUsed.append(factor)
                n /= factor
            else:
                minIFactor = minIFactor + 1
            if minIFactor >= len(factors):
                return None

        return factorsUsed

    for t in range(5, 100):
        # 1. Form the factor base S
        S = genFactorBase(t)
        print("Solving with S=" + str(S))
        
        # 2. Try to writepowers of g as products of elements from the base
        #    Repeat until you have more equations than elements in S
        powerSequence = np.array(range(1, p-1), dtype=int)
        np.random.shuffle(powerSequence)
        equations = []

        for power in powerSequence:
            #power = 143
            n = pow(int(g), int(power), int(p))
            f = primeFactorise(n, S)
            
            if f is None:
                continue

            equations.append((power, f))
            
            if len(equations) > len(S):
                break

        if len(equations) <= len(S):
            print("Failed with " + str(len(equations)) + " equations (" + str(len(S)) + " needed)")
            continue

        # 3. Take logs and use GE to find logs of elements in S
        # 4. Take y and keep multiply by powers of g until you can factor using only elements of S
        # 5. Take logs to find x
        # 6. If this doesn't work, add more elements to S and retry
        

    print("Gave up")


def minimise(f, lim0, lim1, epsilon = 0.00000001, silent=False):
    """
    def bracketing(f, lim0, lim1, iterations = 3):
        s0 = lim0 + (lim1 - lim0) * 1.0/3.0
        s1 = lim0 + (lim1 - lim0) * 2.0/3.0
        if f(s1) < f(s0):
            lim0 = s0
        else:
            lim1 = s1  
        if iterations == 1:
            return (lim0, lim1)
        else:
            return bracketing(f, lim0, lim1, iterations - 1)

    if not silent:
        print("Boundaries:   %f %f" % (lim0, lim1))
    lim0, lim1 = bracketing(f, lim0, lim1)
    if not silent:
        print("Bracketed to: %f %f" % (lim0, lim1))
    """
    # x1 - x0 = 2Rh-h
    # x0 - lim0 = h'-Rh'
    # 2Rh - h = h' - Rh'
    # R = Golden Ratio = (-1 + sqrt(5)) / 2

    niterations = 2900

    lim0 = 0.00763262
    lim1 = 0.00874164

    h = lim1 - lim0
    r = (math.sqrt(5) - 1) / 2.0
    x0 = lim1 - r*h
    x1 = lim0 + r*h
    f0 = f(x0)
    f1 = f(x1)

    #niterations = int(-2.078087 * math.log(epsilon / abs(lim1 - lim0)))

    flim0 = lim0
    flim1 = lim1

    for i in range(3):
        h = r*h
        if f0 > f1:
            # Minimum is in [x0, lim1]
            if not silent:
                print("Reduced to  : %f %f" % (x0, lim1))
            flim0 = x0
            flim1 = lim1
            lim0 = x0
            x0 = x1
            x1 = lim0 + r*h
            f0 = f1
            f1 = f(x1)
        else:
            # Minimum is in [lim0, x1]
            if not silent:
                print("Reduced to  : %f %f" % (lim0, x1))
            flim0 = lim0
            flim1 = x1
            lim1 = x1
            x1 = x0
            x0 = lim1 - r*h
            f1 = f0
            f0 = f(x0)

    res = flim0 + (flim1 - flim0) / 2
    if not silent:
        print("Point is %f" % res)
    return res
    

def minimisemultidim(f, limits, epsilon, point):
    point = np.copy(point)
    limits = np.copy(limits)

    iCycle = 1

    # Initialise direction vectors to basis vectors
    v = []
    for i in range(len(point)):
        t = np.zeros(len(point))
        t[i] = 1
        v.append(t)

    while True:
        print("Start of cycle %i" % iCycle)

        startPosition = np.copy(point)
        currentPosition = np.copy(startPosition)

        # Line Search
        for i in range(0, len(point)):

            # Get limits
            lim0, lim1 = limits

            # Moves point in direction t units
            def getArgsFromDirectionalVector(t):
                return currentPosition + v[i] * t

            # Function to optimise (variables in direction v[i])
            def fn(x):
                return f(*getArgsFromDirectionalVector(x))

            # Units to move towards minimum
            mint = minimise(fn, lim0, lim1, silent=True)

            # New minimum point
            currentPosition = getArgsFromDirectionalVector(mint)

        # Shift directions vector left
        for i in range(len(v) - 1):
            v[i] = v[i + 1]

        # Get direction
        v[-1] = currentPosition - startPosition
        vnorm = np.linalg.norm(v[-1])
        if  vnorm > epsilon:
            v[-1] = v[-1] / vnorm
        print("New direction is " + str(v[-1]))

        # Now, optimise towards this direction
        def fn(x):
            args = startPosition + v[-1] * x
            return f(*args)

        mint = minimise(fn, lim0, lim1, silent=True)
        newpoint = startPosition + v[-1] * mint

        # Get distance moved
        delta = newpoint - point
        distance = np.linalg.norm(delta)
        if distance < epsilon:
            print("Done!")
            print("Result is " + str(newpoint))
            return newpoint

        # We moved a considerable amount. Let's update and try again
        print("End of cycle %i   " % iCycle)
        print("    New x value is    " + str(newpoint))
        print("    New F(x) value is " + str(f(*newpoint)))
        print("-"*50)
        
        point = newpoint
        iCycle = iCycle + 1


        continue

def jacobi(m, b, guess, sortRows = True):
    n = m.shape[0]

    # Sort to avoid dividing by 0
    if sortRows:
        m = np.hstack((m, b.reshape(m.shape[0], 1)))
        for i in range(n):
            m[i:] = np.array(sorted(m[i:], key=lambda x: -x[i]))
        b = m[:,-1]
        m = m[:,:-1]

    # Generate lambdas to solve for xn
    lambdas = []
    for xn in range(n):
        # ax0 + bx1 + cb2 = n
        # x0 = (n - (bx1 + cb2)) / a
        def gen():
            row = m[xn]
            bxn = b[xn]
            rxn = row[xn]
            def f(xs):
                a0 = np.dot(xs, m[xn])
                a1 = xs[xn] * m[xn][xn]
                return (bxn - (a0 - a1)) / rxn
            return f
        lambdas.append(gen())

    for i in range(50):
        newguess = []
        for xn in range(n):
            newguess.append(lambdas[xn](guess))
        guess = newguess
        print("New guess: " + str(guess))
    
# Same as jacobi, but instantly use new values instead of waiting for next iteration
# WARNING: Really really dodgy relaxation
def gaussseidel(m, b, guess, k = 10, p = 1, z = 10, nIterations = 10):
    # Carry out k+p iterations with blending factor w=1. Then z iterations without
    n = m.shape[0]

    # Generate lambdas to solve for xn
    lambdas = []
    for xn in range(n):
        # ax0 + bx1 + cb2 = n
        # x0 = (n - (bx1 + cb2)) / a
        def gen():
            row = m[xn]
            bxn = b[xn]
            rxn = row[xn]
            def f(xs):
                a0 = np.dot(xs, m[xn])
                a1 = xs[xn] * m[xn][xn]
                return (bxn - (a0 - a1)) / rxn
            return f
        lambdas.append(gen())

    # Solve with w=1
    dxk  = 0
    dxkp = 0

    for i in range(k + p):
        nguess = np.copy(guess)
        # Update
        for xn in range(n):
            nguess[xn] = (lambdas[xn](guess))

        # Update relaxation delta factors
        if i == k-1:
            dxk = np.linalg.norm(nguess - guess)
        elif i == k + p - 1:
            dxkp = np.linalg.norm(nguess - guess)

        guess = nguess
        print("Iteration " + str(i) + " is " + str(guess) + " w=1")

    # Solve with optimal w
    w = 2.0 / (1 + math.sqrt(1 - (dxkp/dxk)**(1.0/p)))

    for i in range(z):
        nguess = np.copy(guess)
        for xn in range(n):
            nguess[xn] = (lambdas[xn](guess))
        guess = w * nguess + (1.0 - w) * guess
        print("Iteration " + str(i + k + p) +  " is " + str(guess) + " w=" + str(w))
    
        
    pguess = np.copy(guess)


def main():
    
    def f(x):
        return 25.0/math.pi*(math.log(200*x)/0.16+1.0/(20.0*x))+280  
    minimise(f, None, None)

    return
    m = np.array([[3.0, -1.0, 1.0],
                  [-1.0, 3.0, -1.0],
                  [1.0, -1.0, 3.0]])

    b = np.array([0.0, 0.0, 100.0])

    gaussseidel(m, b, [0.0, 0.0, 0.0])

    return

    f = lambda x, y: 100*((y-x*x)**2) + (1-x)**2
    limits = [-10, 10]
    starting = [-1.0, 1.0]
    minimisemultidim(f, limits, 0.00001, starting)

    return
    mf = lambda x: 1.6*(x**3)+3*(x*x)-2*x
    minimise(mf, 0.0, 1.0) 

    return

    solveDiscreteLog(13, 6, 229)
    return

    #print("%0.20f" % abs(-math.sin(0.8) - differentiateAtPointO2(lambda x: math.cos(x), 0.8)))
    #print("%0.20f" % abs(-math.sin(0.8) - differentiateAtPointO2(lambda x: math.cos(x), 0.8, h=None, m=np.exp(1))))
    #print("%0.20f" % abs(-math.sin(0.8) - differentiateAtPointO2(lambda x: math.cos(x), 0.8, h=None, m=3)))
    testNonLinearSolver()
    return

    m = np.array([[2, -2, 0, 0],
                  [-1, 2, -1, 0],
                  [0, -1, 2, -1],
                  [0, 0, -1, 2]])

    a, d, b = extractTridiagonalVectors(m)

    print(a)
    print(d)
    print(b)

    # points=[(1,2), (3,4), (4,5)]
    points = [(1986,113.5),(1988,132.2),(1990,138.7),(1992,141.5),(1994,137.6),(1996,144.2)]
    interpolateVander(points)

    """
    m = np.array([[1.0/1.0, 1.0/2.0, 1.0/3.0],
                  [1.0/2.0, 1.0/3.0, 1.0/4.0],
                  [1.0/3.0, 1.0/4.0, 1.0/5.0]])

    #b = np.array([1, 0, 0])
    #ge = gaussElimin(m, b)
    #gepp = gaussEliminPP(m, b)
    #print("Gauss Elim (no PP): (%.15f, %.15f, %.15f)" % (ge[0], ge[1], ge[2]))
    #print("Gauss Elim (PP):    (%.15f, %.15f, %.15f)" % (gepp[0], gepp[1], gepp[2]))

    m = np.array([[0.01, 98796], [0.0001, 7896]])

    print("m     : \n" + str(m))
    print("m-1   : \n" + str(np.linalg.inv(m)))
    print("Norm m:   " + str(rowSumNorm(m)))
    print("Norm m-1: " + str(rowSumNorm(np.linalg.inv(m))))
    print("Cond m:   " + str(cond(m)))
    print("Det  m:   " + str(np.linalg.det(m)))
    """

if __name__=="__main__":
    main()