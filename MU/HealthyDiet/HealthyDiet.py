import numpy as np
from scipy.optimize import nnls 
from numpy import array
import json

import SocketServer

def solveXAEqualsBWConstraints(a, b):
    # x A = B
    # A.T X.T = B.T
    x, rnorm = nnls(a.transpose(), b.transpose())
    return x.transpose()

def computeFoodWeights(target, foodMatrix):
    return solveXAEqualsBWConstraints(foodMatrix, target)

def constructFoodMatrixFromDict(nutritionLabels, obj):
    # food0calories food0protein ...
    # food1calories food1protein ...
    matrix = np.zeros((len(obj), len(nutritionLabels)))
    foodLabels = []

    iFood = 0
    for key, value in obj.items():
        iLabel = 0
        foodLabels.append(key)
        for label in nutritionLabels:
            matrix[iFood, iLabel] = value.get(label, 0)
            iLabel = iLabel + 1
        iFood = iFood + 1

    return matrix, foodLabels

def computeFoodCombination(targetWLabels, foodDictionary):
    target = targetWLabels[:,1]
    foodMatrix, foodLabels = constructFoodMatrixFromDict(targetWLabels[:, 0], foodDictionary)
    weights = computeFoodWeights(target, foodMatrix)

    nutritionalOutcomeWithLabels = list(zip(targetWLabels[:,0], weights.dot(foodMatrix)))
    weightsWithLabels = list(zip(foodLabels, weights))
    
    answer = {
        "weightsWithLabels": weightsWithLabels,
        "nutritionalOutcome": nutritionalOutcomeWithLabels
    }

    return answer

def computeFoodCombinationJson(jsonInput):
    obj = json.loads(jsonInput)
    answer = computeFoodCombination(array(obj["targetWLabels"]), obj["foodDictionary"])
    return json.dumps(answer)


class MyTCPHandler(SocketServer.StreamRequestHandler):
    def handle(self):
        self.data = self.rfile.readline().strip()
        print("Receiving " + self.data)
        try:
            self.wfile.write(computeFoodCombinationJson(self.data))
        except Exception as e:
            self.wfile.write("Error: " + str(e))

def main():
    """
    input = {
        "targetWLabels": [
            ["calories", 2080],
            ["protein", 50],
            ["fat", 70],
            ["saturated fat", 24],
            ["carbohydrates", 310],
            ["sugars", 90],
            ["sodium", 2.3],
            ["fibre", 30],
        ],
        "foodDictionary": {
            "cheese": {
                "calories": 300,
                "protein": 20,
                "sugars": 1
            },
            "spinach": {
                "calories": 20,
                "fibre": 5
            }
        }
    }

    inputJson = json.dumps(input)

    answer = computeFoodCombinationJson(inputJson)

    print(answer)
    """

    HOST, PORT = "localhost", 2039
    server = SocketServer.TCPServer((HOST, PORT), MyTCPHandler)
    server.serve_forever()

if __name__=="__main__":
    main()