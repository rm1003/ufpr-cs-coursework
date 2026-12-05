removeUlti :: [a] -> [a]
removeUlti [] = []
removeUlti [_] = []
removeUlti (x:xs) = x : removeUlti xs

main :: IO()
main = do
	let lista = [1,2,3,4]
	print (removeUlti lista)
