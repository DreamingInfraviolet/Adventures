import cv2

class Source(object):
    def __enter__(self):
        return self

    def __exit__(self, exc_type, exc_value, traceback):
        pass

class ImageSource(Source):
    def __init__(self, path):
        self.image = cv2.imread(path)

    def frame(self):
        return True, self.image.copy()

class CameraSource(Source):
    def __init__(self):
        self.cap = cv2.VideoCapture(0)

    def frame(self):
        return self.cap.read()

    def __exit__(self, exc_type, exc_value, traceback):
        self.cap.release()