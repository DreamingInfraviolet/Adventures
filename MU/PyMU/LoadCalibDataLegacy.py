# These are previous attempts and experiments that have been abandoned but kept for
# their historical significance.
"""
# M * leftMatrix = rightMatrix (conversion from 3d to 2d), in homogenous coordinates.
# leftMatrix: x1 x2 ... xn | y1 y2 ... yn | 1 1 ... 1
# rightMatrix: u1 u2 ... un | v1 v2 ... vn | 1 1 ... 1
def extractMatricesFromData(data):
    leftMatrix = data[:,0:3].transpose()
    rightMatrix = data[:,3:5].transpose()

    # Add a row of homogeneous 1's to each
    leftMatrix = np.append(leftMatrix, np.ones(shape=(1, leftMatrix.shape[1])), axis=0)
    rightMatrix = np.append(rightMatrix, np.ones(shape=(1, rightMatrix.shape[1])), axis=0)

    return (leftMatrix, rightMatrix)

# WORKS
def solveXAEqualsB(a, b):
    # x A = B
    # A.T X.T = B.T
    # x.T = A.T.pinv B.T
    # x = (A.T.pinv B.T).T
    return np.dot(np.linalg.pinv(a.transpose()), b.transpose()).transpose()

def getExtrinsicCameraMatrix(leftMatrix, rightMatrix):
    return solveXAEqualsB(leftMatrix, rightMatrix)

def getCameraLocation(cameraMatrix):
    return -np.dot(cameraMatrix[:,:3].transpose(), cameraMatrix[:,3])

def calibrateCamera3D(data):
    # Get left (3D) and right (2D) matrices with homogenous components set to 1.
    leftMatrix, rightMatrix = extractMatricesFromData(data)
    # Get extrinsic matrix. Does not describe fov due to perspective division being missing!!
    # Since the 2D points have w=1, that information is lost. But it's still good for basic transform.
    m = getExtrinsicCameraMatrix(leftMatrix, rightMatrix)
    
    

    verificationRightMatrix = np.dot(m, leftMatrix)
        
    # dot is matrix multiplication
    m = solveXAEqualsB(leftMatrix, rightMatrix)

    verificationRightMatrix = np.dot(m, leftMatrix)

    cameraPosition = np.dot(m,array([0,0,0,1]))

    # Plot 3D leftMatrix
    fig = plt.figure()
    ax = fig.gca(projection="3d")
    ax.plot(leftMatrix2[0,:], leftMatrix2[1,:], leftMatrix2[2,:],'k.')

    # Plot right matrix
    fig = plt.figure()
    ax = fig.gca()
    ax.plot(rightMatrix[0,:], rightMatrix[1,:], "r.")
    # Plot computed right matrix
    fig = plt.figure()
    ax = fig.gca()
    ax.plot(leftMatrix2[0,:], leftMatrix2[1,:], "k.")
    
    plt.show()
"""
