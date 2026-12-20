'''Visualises the data file for cs410 camera calibration assignment
To run: %run LoadCalibData.py
'''
import numpy as np
from numpy import array
import matplotlib.pyplot as plt
from mpl_toolkits.mplot3d import axes3d

def reproject(data, matrix):
    leftMatrix = data[:,0:3].transpose()
    leftMatrix = np.append(leftMatrix, np.ones(shape=(1, leftMatrix.shape[1])), axis=0)

    rightMatrix = np.dot(matrix, leftMatrix)
    rightMatrix /= rightMatrix[2]
    
    return rightMatrix

def visualiseCameraCalibration3D (data, matrix):

    rightMatrix = reproject(data, matrix)
    
    fig = plt.figure()
    ax = fig.gca()
    ax.plot(rightMatrix[0,:], rightMatrix[1,:], "g*", data[:,3], data[:,4], "k.")

def evaluateCameraCalibration3D(data, matrix):
    a = reproject(data, matrix)[:2]
    b  = data[:,3:5].transpose()
    
    distances = np.linalg.norm(a-b, axis=0)
    
    print("Mean:     " + str(np.average(distances)))
    print("Variance: " + str(np.var(distances)))
    print("Minimum:  " + str(np.min(distances)))
    print("Maximum:  " + str(np.max(distances)))

def calibrateCamera3D(data):
    
    rv1 = np.hstack((np.repeat(data[:,:3], 2, axis=0), np.ones(shape=(data.shape[0]*2, 1))))
    rv2 = np.zeros(shape=(data.shape[0]*2, 1))
    rv2[::2]  = -data[:,3:4]
    rv2[1::2] = -data[:,4:5]
    
    matrix = np.zeros((data.shape[0]*2, 12))
    matrix[::2, 0:4] = np.hstack((data[:,:3], np.ones(shape=(data.shape[0], 1))))
    matrix[1::2, 4:8] = matrix[::2, 0:4]
    matrix[:, 8:12] = rv1 * rv2
    
    AtA = np.dot(matrix.transpose(), matrix)
    
    eigenvalues, eigenvectors = np.linalg.eig(AtA)
    smallest = eigenvectors[:,np.argmin(eigenvalues)]
    return smallest.reshape(3, 4)
    
def main():
    print("Start")
    data = np.loadtxt('data.txt')
    matrix = calibrateCamera3D(data)
    visualiseCameraCalibration3D(data, matrix)
    evaluateCameraCalibration3D(data, matrix)

if __name__=="__main__":
    main()