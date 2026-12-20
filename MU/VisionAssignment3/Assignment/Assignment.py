""" Simple example code for reading an image from a webcam
and manipulating pixels within the resulting image """

import numpy as np
import cv2

class Source(object):
    """
        Represents an abstract image source.
    """
    def __enter__(self):
        return self

    def __exit__(self, exc_type, exc_value, traceback):
        pass

class ImageSource(Source):
    """
        A file image source.
    """
    def __init__(self, path):
        self.image = cv2.imread(path)

    def frame(self):
        return True, self.image.copy()

class CameraSource(Source):
    """
        A camera image source.
    """
    def __init__(self):
        self.cap = cv2.VideoCapture(0)

    def frame(self):
        return self.cap.read()

    def __exit__(self, exc_type, exc_value, traceback):
        self.cap.release()

class Grid(object):
    """
        A checkboard grid object
    """
    def __init__(self, widthInnerEdges, heightInnerEdges, image):
        self.widthInnerEdges = widthInnerEdges
        self.heightInnerEdges = heightInnerEdges
        self.imageShape = image.shape

        # Find the chess board corners
        self.found, self.corners = cv2.findChessboardCorners(image, (widthInnerEdges, heightInnerEdges), None)

        # If found, add object points, image points (after refining them)
        if self.found == True:
            # termination criteria
            criteria = (cv2.TERM_CRITERIA_EPS + cv2.TERM_CRITERIA_MAX_ITER, 30, 0.001)

            # Improve accuracy to sub-pixel level
            cv2.cornerSubPix(image, self.corners, (11,11), (-1,-1), criteria)
            

    def draw(self, image):
        # Draw and display the corners
        cv2.drawChessboardCorners(image, (self.widthInnerEdges, self.heightInnerEdges), self.corners, self.found)

    def generateFake3DGrid(self):
        objp = np.zeros((self.widthInnerEdges*self.heightInnerEdges, 3), np.float32)
        objp[:,:2] = np.mgrid[0:self.widthInnerEdges, 0:self.heightInnerEdges].T.reshape(-1,2)
        return objp

    def calibrateCamera(self):
        
        return cv2.calibrateCamera([self.generateFake3DGrid()], [self.corners], self.imageShape[::-1], None, None)

'''
def getAbsoluteCameraMatrix(intrinsicMatrix, rvec, tvec):
    """
        Given an intrinsic matrix, rvec, and tvec, it computes the entire camera transform matrix.
    """
    ret34 = np.zeros((3, 4))

    rotationMatrix3, _ = cv2.Rodrigues(rvecs[0])
    ret34[:3, :3] = rotationMatrix3
    tvec = tvec.reshape((3))
    ret34[:, 3] = tvec
    return np.dot(intrinsicMatrix, ret34)
'''

def overlayImage(source, destination):
    """
        Overlays one image on top of another.
    """
    result_grey = cv2.cvtColor(source, cv2.COLOR_BGR2GRAY)
    ret, mask = cv2.threshold(result_grey, 1, 255, cv2.THRESH_BINARY)
    mask_inv = cv2.bitwise_not(mask)
    roi = cv2.bitwise_and(source, source, mask=mask)
    im2 = cv2.bitwise_and(destination, destination, mask=mask_inv)
    return cv2.add(im2, roi)

# Main code block

# with Source.ImageSource("image.jpg") as source:
with CameraSource() as source:
    with ImageSource("overlay.jpg") as overlay:
        while (True):
        
            if cv2.waitKey(1) & 0xFF == ord('q'):
                break

            # capture a frame
            ret, colourImage = source.frame()

            if not ret:
                continue

            # Find grid
            grid = Grid(9, 6, cv2.cvtColor(colourImage, cv2.COLOR_BGR2GRAY))

            if not grid.found:
                cv2.imshow("image", colourImage)
                print("Grid not found")
                continue

            # Get the camera parameters
            ret, intrinsicCameraMatrix3, dist, rvecs, tvecs = grid.calibrateCamera()

            # Undistort image
            colourImage = cv2.undistort(colourImage, intrinsicCameraMatrix3, dist)

            # Get homography matrix
            homography = cv2.findHomography(grid.generateFake3DGrid(), grid.corners)[0]

            # Scale homography so that the image wouldn't be too big
            scaleMat = np.array([[1/colourImage.shape[1]*(grid.widthInnerEdges-1), 0, 0],
                                   [0, 1/colourImage.shape[0]*(grid.heightInnerEdges), 0], [0, 0, 1]])
            homography = np.dot(homography, scaleMat)

            # Transform overlay image
            transformedImage = cv2.warpPerspective(overlay.frame()[1], homography, (colourImage.shape[1], colourImage.shape[0]))
        
            # Overlay image onto the screen
            overlayedImage = overlayImage(transformedImage, colourImage)
            
            # Draw the grid just for fun
            grid.draw(overlayedImage)

            # Show image on checkerboard
            cv2.imshow("image", overlayedImage)


            """
            # (unused code experiments)
            # The camera transform matrix
            absoluteCameraMatrix = getAbsoluteCameraMatrix(intrinsicCameraMatrix3, rvecs[0], tvecs[0])
            
            # Reproject points
            gridPointsIn3D = grid.generateFake3DGrid()
            gridPointsIn3D = gridPointsIn3D.transpose()
            gridPointsIn3D = np.vstack((gridPointsIn3D, np.ones((1, gridPointsIn3D.shape[1]))))

            # Works
            reprojection = np.dot(absoluteCameraMatrix, gridPointsIn3D);
            reprojection /= reprojection[2, :]
            reprojection = reprojection[:2, :]
            reprojection = reprojection.transpose()


            # Scale image into gridW*gridH, then transform
            # Scale it up a bit too to lessen visibility of pixel errors
            scaleOffset = 0.1
            quad = np.array([[-scaleOffset, -scaleOffset, 0, 1],
                             [-scaleOffset, grid.heightInnerEdges-1+scaleOffset, 0, 1],
                             [grid.widthInnerEdges-1+scaleOffset, grid.heightInnerEdges-1+scaleOffset, 0, 1],
                             [grid.widthInnerEdges-1+scaleOffset, -scaleOffset, 0, 1]])
            quad = quad.transpose()
            quad = np.dot(absoluteCameraMatrix, quad)
            quad /= quad[2, :]
            quad = quad.transpose()
            quad = quad[:, :2]
            cv2.fillPoly(colourImage, np.int32([quad]), (1, 0, 0))

            grid.draw(colourImage)
            cv2.imshow( "image", colourImage)
        
            '''
            result = cv2.warpAffine(colourImage, cameraMatrix[:2,:], colourImage.shape[:2])

            a = grid.corners
            a = a.reshape((a.shape[0], a.shape[2]))
            a = a.transpose()
            a = np.vstack((a, np.ones((1, a.shape[1]))))
        
            print(cameraMatrix)
            print(a)
            b = np.dot(cameraMatrix, a)[0:2,:].transpose()
        
            print(b)
            '''

            """

        
# release everything
cv2.destroyAllWindows()