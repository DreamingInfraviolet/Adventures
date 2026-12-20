
doubleUs :: Num a => a -> a -> a
doubleUs x y = x*2 + y*2

doubleUs2 :: Num a => a -> a -> a
doubleUs2 x y = doubleMe x + doubleMe y

doubleMe :: Num a => a -> a
doubleMe x = x + x

doubleSmallNumber :: (Num a, Ord a) => a -> a
doubleSmallNumber x = if x > 100 then x else x + x

doubleSmallNumber' :: (Num a, Ord a) => a -> a
doubleSmallNumber' x = (if x > 100 then x else x + x) + 1

length' :: Num a => [a] -> a
length' xs = sum [ 1 | _ <- xs ]

chapter1 :: IO ()
chapter1 = do
   print $ 2+15
   print $ 49*100
   print $ 124-231
   print $ 5/2
   print $ 5 * (-3)
   print $ True && True
   print $ True || False
   print $ not False
   print $ 5 == 5
   print $ 2 /= 3
   print $ succ 5
   print $ max 1 2
   print $ min 1 2
   print $ doubleMe 2
   print $ doubleUs 2 3.2
   print $ doubleUs 2 3 + doubleMe 4
   print $ doubleUs2 2 3
   print $ doubleSmallNumber 50
   print $ doubleSmallNumber 500
   print $ doubleSmallNumber' 50
   print $ [1,2,3,4] == [1,2,3,4]
   print $ [1..8] == [1,2,3,4,5,6,7,8]
   print $ [1,3..8] == [1,3,5,7]
   print $ ([1,2,3,4] ++ [5,6,7,8]) == [1,2,3,4,5,6,7,8]
   print $ ("Hello" ++ " " ++ "World!") == "Hello World!"
   print $ (1 : 2 : [3,4,5]) == [1,2,3,4,5]
   print $ (1 : 2 : []) == [1,2,3]
   print $ "Hello" !! 4 == 'o'
   print $ [0,1,2,3,4] !! 4 == 4
   print $ ([1,2,3] > [3,2,1]) == False
   print $ max [1,2] [3,4] == [3,4]
   print $ "hi" < "ho"
   print $ "hey" == "hey"
   print $ head [1,2,3] == 1
   print $ tail [1,2,3] == [2,3]
   print $ last [1,2,3] == 3
   print $ init [1,2,3] == [1,2]
   print $ length [1,2,3,4,5] == 5
   print $ null [1,2,3] == False
   print $ null [] == True
   print $ elem 1 [1,2,3] == True
   print $ elem 0 [1,2,3] == False
   print $ sum [1,2,3] == 6
   print $ product [1,2,3] == 6
   print $ ['a'..'c'] == ['a','b','c']
   print $ ['a','b'] == "ab"
   print $ [3,2..1] == [3,2,1]
   print $ take 3 [3,4..] == [3,4,5]
   print $ take 3 (cycle [1,2]) == [1,2,1]
   print $ take 4 (repeat 1) == [1,1,1,1]
   print $ replicate 4 1 == [1,1,1,1]
   print $ [x*2 | x <- [1..3]] == [2,4,6]
   print $ [x*2 | x <- [1..3], x*2==4] == [4]
   print $ [ if even x then "EVEN" else "ODD" | x <- [1..5], x < 3] == ["ODD", "EVEN", "ODD"]
   print $ [x ++ " " ++ y | x <- ["a", "an"], y <- ["cat", "dog", "alien"]] == ["a cat", "a dog", "a alien", "an cat", "an dog", "an alien"]
   print $ length' [1,2,3] == length [1,2,3]
   print $ (1,"a",'b')
   print $ fst (1,'a')
   print $ snd (1,'a')
   print $ zip [1,2,3,4] [5,6,7,8] == [(1,5), (2,6), (3,7), (4,8)]
   print $ zip [1..] ['a','b'] == [(1,'a'), (2,'b')]

   print $ (read "5" :: Int) == 5

main :: IO ()
main = do
  chapter1
