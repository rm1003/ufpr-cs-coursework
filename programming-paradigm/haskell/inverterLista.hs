inverterLista :: [a] -> [a]
inverterLista [] = []
inverterLista (x:xs) = inverterLista xs ++ [x]

main :: IO()
main = do
	let lista = [1,2,3,4,5]
	print (inverterLista lista)
