

import sys, cv2, scipy, numpy


cap = cv2.VideoCapture(0)

while True:
    # Capture frame-by-frame
    ret, frame = cap.read()
    frame = numpy.array(cv2.cvtColor(frame, cv2.COLOR_BGR2GRAY)).astype(float)/255

    

    fft = numpy.array(scipy.fft(frame))
    cv2.imshow("fft", numpy.abs(fft))
    cv2.imshow("fft2", numpy.angle(fft))

    fft = abs(fft) * numpy.exp(1j * numpy.angle(fft))

    frame = numpy.real(scipy.ifft(fft))

    cv2.imshow("img", frame)



    cv2.waitKey(1)

sys.exit(0)

import fourier_experiments as project

project.main()