import cv2
import numpy as np

class Grid(object):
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