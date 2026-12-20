import Control.Applicative
import Control.Monad
import System.IO


main :: IO ()
main = do
    a0_temp <- getLine
    let a0_t = words a0_temp
    let a0 = read $ a0_t!!0 :: Int
    let a1 = read $ a0_t!!1 :: Int
    let a2 = read $ a0_t!!2 :: Int
    b0_temp <- getLine
    let b0_t = words b0_temp
    let b0 = read $ b0_t!!0 :: Int
    let b1 = read $ b0_t!!1 :: Int
    let b2 = read $ b0_t!!2 :: Int
    print $ getPoint a0 b0 + getPoint a1 b1 + getPoint a2 b2
    print $ getPoint b0 a0 + getPoint b1 a1 + getPoint b2 a2

getPoint proposition opposition = if proposition > opposition then 1 else 0

getMultipleLines :: Int -> IO [String]

getMultipleLines n
    | n <= 0 = return []
    | otherwise = do
        x <- getLine
        xs <- getMultipleLines (n-1)
        let ret = (x:xs)
        return ret
