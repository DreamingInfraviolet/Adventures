import numpy as np
import pandas as pd
import math
import matplotlib as plot
import keras
import sys
import os
import scipy.optimize as optimize
from keras import regularizers

os.environ['TF_CPP_MIN_LOG_LEVEL'] = '3'
os.environ["CUDA_DEVICE_ORDER"] = "PCI_BUS_ID"   # see issue #152
os.environ["CUDA_VISIBLE_DEVICES"] = ""

np.random.seed(0)

def applyFunctionToColumn(matrix, column, function):
  matrix[:,column]=np.vectorize(function)(matrix[:,column])

def replaceNANWithNumber(matrix, number=-1):
  matrix[np.vectorize(lambda x: not isinstance(x, str) and math.isnan(x))(matrix)]=-1

def categoriseByString(matrix, column):
  embarked_classes, embarked_indices = np.unique(matrix[:,column], return_inverse=True)
  matrix[:,column] = embarked_indices

def normaliseColumns(matrix):
  colMin = np.min(matrix, 0)
  colMax = np.max(matrix, 0)

  # x = (x - min) / (max - min)
  matrix[:,:] = (matrix - colMin) / (colMax - colMin)

def prepare_X(matrix_in):
  matrix = np.delete(matrix_in, [2, 7], axis=1)
  # Prepare data
  # Turn 'male' and 'female' to '1' and '0'
  categoriseByString(matrix, 2)
  # Do the same to embarked
  applyFunctionToColumn(matrix, -1, str)
  categoriseByString(matrix, -1)
  # Do the same for cabin
  applyFunctionToColumn(matrix, -2, str)
  categoriseByString(matrix, -2)
  # Do the same for parch
  applyFunctionToColumn(matrix, -5, str)
  categoriseByString(matrix, -5)
  # NAN->-1
  replaceNANWithNumber(matrix)

  # Get rid of id
  matrix = matrix[:,1:]

  normaliseColumns(matrix)

  return matrix

def createModel(train_X_shape_1, nLayerUnits, aReg, bReg):
    model = keras.models.Sequential()
    model.add(keras.layers.Dense(units=nLayerUnits, activation='relu', input_dim = train_X_shape_1,
                                 kernel_regularizer=regularizers.l2(aReg),
                                 activity_regularizer=regularizers.l1(bReg)))
    model.add(keras.layers.Dense(units=2, activation='softmax'))
    opt = keras.optimizers.SGD(lr=0.01)
    model.compile(loss='categorical_crossentropy', optimizer = opt, metrics=['accuracy'])
    return model

def deleteModel(model):
  del model
  keras.backend.clear_session()


def genEvaluate(train_X, train_y, cross_val_X, cross_val_y):
  def evaluate(args):
    nLayerUnits = int(args[0])
    epochs = int(args[1])
    aReg = 0
    bReg = 0

    np.random.seed(0)

    print("-"*80)
    print("Hidden layer units: " + str(nLayerUnits))
    print("Epochs:             " + str(epochs))
    print("aReg:               " + str(aReg))
    print("bReg:               " + str(bReg))

    if nLayerUnits < 1 or nLayerUnits > 1000 or epochs < 40 or epochs > 10000 or aReg < 0 or aReg > 5 or bReg < 0 or bReg > 5:
      return 999999999

    model = createModel(train_X.shape[1], nLayerUnits, aReg, bReg)

    model.fit(train_X, keras.utils.to_categorical(train_y, num_classes=None), epochs=epochs, batch_size=128, verbose=0)
    loss, acc = model.evaluate(cross_val_X, keras.utils.to_categorical(cross_val_y, num_classes=None))

    deleteModel(model)

    print("Accuracy: " + str(acc))
    print("Loss      " + str(loss))
    return -acc

  return evaluate



def main():
  cross_val_percentage = 20
  
  train = pd.read_csv("train.csv").as_matrix()
  test = pd.read_csv("test.csv").as_matrix()

  np.random.shuffle(train)
  cross_val_threshold = int(train.shape[0] * (cross_val_percentage / 100.0))
  cross_val = train[:cross_val_threshold,:]
  full_train = train
  train = train[cross_val_threshold:,:]

  print("Training data shape " + str(train.shape))
  print("Test data shape     " + str(test.shape))

  full_train_X = prepare_X(np.delete(full_train, 1, axis=1))
  full_train_y = full_train[:,1].reshape((-1,1))

  train_X = prepare_X(np.delete(train, 1, axis=1))
  train_y = train[:,1].reshape((-1,1))

  test_passenger_IDs = test[:, 0]
  test_X = prepare_X(test)

  cross_val_X = prepare_X(np.delete(cross_val, 1, axis=1))
  cross_val_y = cross_val[:,1].reshape((-1,1))

  evaluate = genEvaluate(train_X, train_y, cross_val_X, cross_val_y)
  optimal = optimize.minimize(evaluate, [5, 60], method="Powell", options={"disp": True}).x

  optimalNLayerUnits = int(optimal[0])
  optimalIterationCount = int(optimal[1])
  optimalAReg = 0
  optimalBReg = 0

  print("OPTIMAL " + "-"*80)
  print("Hidden layer units: " + str(optimalNLayerUnits))
  print("Epochs:             " + str(optimalIterationCount))
  print("aReg:               " + str(optimalAReg))
  print("bReg:               " + str(optimalBReg))

  model = createModel(train_X.shape[1], optimalNLayerUnits, optimalAReg, optimalBReg)
  model.fit(full_train_X, keras.utils.to_categorical(full_train_y, num_classes=None), epochs=optimalIterationCount, batch_size=128)
  
  predictions = np.argmax(model.predict(test_X), axis=1)
  predictions = np.array(list(zip(test_passenger_IDs, predictions)))
  
  pd.DataFrame(predictions, columns = ["PassengerId", "Survived"]).to_csv("result.csv", index=False)

if __name__=="__main__":
  main()