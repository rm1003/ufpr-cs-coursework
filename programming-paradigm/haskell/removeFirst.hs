removeFirst :: [a] -> [a]
removeFirst [] = []
removeFirst (_:xs) = xs

main :: IO()
main = do
	let lista = [1,2,3,4]
	print(removeFirst lista)
	print(removeFirst lista)
