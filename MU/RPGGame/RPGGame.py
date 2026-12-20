import math
import random 

class Dice(object):
    def roll(self):
        return random.randint(1, 6)

class Character(object):
    pass

class Location(object):
    pass

def main():
    player1 = Character()
    player2 = Character()
    
    dice = Dice()

if __name__=="__main__":
    main()