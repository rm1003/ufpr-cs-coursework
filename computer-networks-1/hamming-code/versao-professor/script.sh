#!/bin/bash

echo "Compilando..."

make
if [ $? -ne 0 ]; then
    echo "Falha na compilação"
    exit 1
fi


echo -e "\n=== Teste 1: Arquivo pequeno ('aaaa') ==="
echo -n "aaaa" > teste.txt
time ./hamming -e teste.txt
time ./hamming -d teste.hamming

echo -e "\nOriginal (hexdump):"
hexdump -C teste.txt
echo -e "\nDecodificado (hexdump):"
hexdump -C teste.dec

diff teste.txt teste.dec
if [ $? -eq 0 ]; then
    echo "SUCESSO: Arquivos idênticos"
else
    echo "FALHA: Arquivos diferentes"
fi
rm -f teste.txt teste.hamming teste.dec
echo -e "=========================================================="

echo -e "\n=== Teste 2: Arquivo binário aleatório (416 bytes) ==="
dd if=/dev/urandom of=aleatorio.bin bs=1 count=416 status=none
time ./hamming -e aleatorio.bin
time ./hamming -d aleatorio.hamming

diff aleatorio.bin aleatorio.dec
if [ $? -eq 0 ]; then
    echo "SUCESSO: Arquivos idênticos"
else
    echo "FALHA: Arquivos diferentes"
    echo "Diferenças (hexdump):"
    cmp -l aleatorio.bin aleatorio.dec | head -n 10
fi
rm -f aleatorio.bin aleatorio.hamming aleatorio.dec
echo -e "=========================================================="

echo -e "\n=== Teste 3: Arquivo com 5 bytes (40 bits) ==="
echo -n "12345" > teste5.txt
./hamming -e teste5.txt
./hamming -d teste5.hamming

echo "Original (5 bytes):"
hexdump -C teste5.txt
echo "Decodificado:"
hexdump -C teste5.dec

diff teste5.txt teste5.dec
if [ $? -eq 0 ]; then
    echo "SUCESSO: Arquivos idênticos"
else
    echo "FALHA: Arquivos diferentes"
fi
rm -f teste5.txt teste5.hamming teste5.dec
echo -e "=========================================================="

echo -e "\n=== Teste 4: Arquivo https://www.gutenberg.org/cache/epub/200/pg200.txt (7.9 MB) ==="
time ./hamming -e livro.txt
time ./hamming -d livro.hamming

diff livro.txt livro.dec
if [ $? -eq 0 ]; then
    echo "SUCESSO: Arquivos idênticos"
else
    echo "FALHA: Arquivos diferentes"
    echo "Diferenças (hexdump):"
    cmp -l livro.txt livro.dec | head -n 10
fi
echo -e "\nTamanho dos arquivos:"
du -h livro.txt
du -h livro.hamming
du -h livro.dec
rm -f livro.hamming livro.dec
echo -e "=========================================================="

echo -e "\n=== Teste 5: https://www.gutenberg.org/files/22946/mp3/22946-01.mp3 (27.0 MB) ==="
time ./hamming -e 22946.mp3

: <<'BLOCO'
# bloco que você quer corromper (0-based)
BLOCK=100
# posições dentro dos 31 bits (0 a 30)
BIT1=5
BIT2=10

# cada bloco ASCII tem 32 bytes
BASE=$(( BLOCK * 32 ))
OFF1=$(( BASE + BIT1 ))
OFF2=$(( BASE + BIT2 ))

for OFF in $OFF1 $OFF2; do
  OLD=$(dd if=22946.hamming bs=1 skip=$OFF count=1 2>/dev/null)
  # só faz sentido em '0' ou '1'
  if [ "$OLD" = "0" ]; then NEW=1
  elif [ "$OLD" = "1" ]; then NEW=0
  else
    echo "Offset $OFF não aponta pra um bit ASCII (é '$OLD'), pulando…"
    continue
  fi
  printf "%s" "$NEW" | dd of=22946.hamming bs=1 seek=$OFF conv=notrunc status=none
  echo "Flipped bloco $BLOCK, bit $((OFF-BASE)) (ascii‐offset $OFF): $OLD → $NEW"
done
BLOCO

time ./hamming -d 22946.hamming

diff 22946.mp3 22946.dec
if [ $? -eq 0 ]; then
    echo "SUCESSO: Arquivos idênticos"
else
    echo "FALHA: Arquivos diferentes"
    echo "Diferenças (hexdump):"
    cmp -l 22946.mp3 22946.dec | head -n 10
fi
echo -e "\nTamanho dos arquivos:"
du -h 22946.mp3
du -h 22946.hamming
du -h 22946.dec
rm -f 22946.hamming 22946.dec
echo -e "=========================================================="

echo -e "\n=== Teste 6: Arquivo https://www.gutenberg.org/cache/epub/24169/pg24169.txt (609 kB) ==="
time ./hamming -e libai.txt
time ./hamming -d libai.hamming

diff libai.txt libai.dec
if [ $? -eq 0 ]; then
    echo "SUCESSO: Arquivos idênticos"
else
    echo "FALHA: Arquivos diferentes"
    echo "Diferenças (hexdump):"
    cmp -l libai.txt libai.dec | head -n 10
fi
echo -e "\nTamanho dos arquivos:"
du -h libai.txt
du -h libai.hamming
du -h libai.dec
rm -f libai.hamming libai.dec
echo -e "=========================================================="

echo -e "\nLimpando arquivos make clean..."
make clean
echo -e "\nTodos os testes concluídos!"