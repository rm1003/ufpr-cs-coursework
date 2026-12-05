somaParLista :: Integral a => [a] -> a
somaParLista [] = 0
somaParLista (x:xs) | mod x 2 == 0 = x + somaParLista xs
					| otherwise = somaParLista xs

main :: IO()
main = do
	let lista = [1,2,3,0]
	print(somaParLista lista)
