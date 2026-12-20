import cv2
import numpy as np

chessboardW, chessboardH = (7, 5)

def getCheckerPoints(image):
    retval, corners = cv2.findChessboardCorners(image, (chessboardW, chessboardH))
    if not retval:
        return False
    else:
        corners = cv2.cornerSubPix(image, corners, (5, 5), (1, 1), (cv2.TERM_CRITERIA_EPS + cv2.TERM_CRITERIA_MAX_ITER, 100, 0.001))
        return corners        

def main():
    cam = cv2.VideoCapture(0)

    while(True):
        # Capture frame-by-frame
        ret, frame = cam.read()

        corners = getCheckerPoints(frame)
        if(corners):
            cv2.drawChessboardCorners(frame, (chessboardW, chessboardH), corners, True)

            # Our operations on the frame come here
            # gray = cv2.cvtColor(frame, cv2.COLOR_BGR2GRAY)

            # Display the resulting frame
            cv2.imshow('frame',frame)
        if cv2.waitKey(1) & 0xFF == ord('q'):
            break
        
    cam.release()
    cv2.destroyAllWindows()

if __name__=="__main__":
    main()