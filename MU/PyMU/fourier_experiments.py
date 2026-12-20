
import cv2
import numpy
import math

radius = 0

def main():
    cap = cv2.VideoCapture(0)
    i = 0
    while True:
        # Capture frame-by-frame
        ret, frame = cap.read()
        frame = cv2.cvtColor(frame, cv2.COLOR_BGR2GRAY)

        # Our operations on the frame come here
        # frame = cv2.fastNlMeansDenoising(frame)
        frame = cv2.normalize(frame.astype("float"), None, 0.0, 1.0, cv2.NORM_MINMAX)

        fourier = cv2.dft(frame)
        
        rows, cols = fourier.shape
        #radius = (i // 100) % (max(cols, rows)//2 + 100)

        def changeRadius(r):
            global radius
            radius = r

        cv2.createTrackbar('radius', 'fourier', 0, 1000, changeRadius)

        # generating vignette mask using Gaussian kernels
        #vignetteParam = i % 40000
        #gaussKernel1 = cv2.getGaussianKernel(cols,vignetteParam)
        #gaussKernel2 = cv2.getGaussianKernel(rows,vignetteParam)
        #c = gaussKernel2*gaussKernel1.T
        #d = c/c.max()
        #d = numpy.ones(d.shape, d.dtype) - d
        #fourier = fourier*d
        
        #cv2.circle(fourier, (cols//2, rows//2), radius, 0, thickness=-1)

        circleMask = numpy.zeros((rows, cols), dtype=numpy.float32)
        cv2.circle(circleMask, (cols//2, rows//2), radius, 255, thickness=-1)
        fourier = fourier * circleMask

        frame = cv2.idft(fourier)
        frame = cv2.normalize(frame, None, 0.0, 1.0, cv2.NORM_MINMAX)
        
        i = i + 200
        
        # Display the resulting frame
        scale = 2
        cv2.imshow('frame', cv2.resize(frame, (frame.shape[1] * scale, frame.shape[0] * scale)))
        cv2.imshow('fourier', cv2.resize(fourier, (fourier.shape[1] * scale, fourier.shape[0] * scale)))
        if cv2.waitKey(1) & 0xFF == ord('q'):
            break

    # When everything done, release the capture
    cap.release()
    cv2.destroyAllWindows()

if __name__ == "__main__":
    main()