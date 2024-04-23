# Loja de Roupas em C

Projeto acadêmico de terminal para registrar vendas e consultar relatórios por data. O menu permite consultar faturamento bruto diário, quantidade de clientes e itens mais vendidos.

## Como compilar e executar

No Windows, com GCC disponível, execute na raiz do projeto.

```powershell
gcc src/loja.c -o loja.exe
.\loja.exe
```

Em um terminal Linux ou macOS com GCC instalado, use `gcc src/loja.c -o loja` e depois `./loja`.

A versão principal está em `src/loja.c`. A versão inicial foi preservada em `versoes/versao-inicial.c` para consulta. Ela usa a função POSIX `setenv` e requer um ambiente compatível para compilar. Ao emitir o relatório de vendas, o programa pode gravar `loja_roupa.dat` no diretório de execução.

Os arquivos originais de código têm última modificação em 23/04/2024. O README e a organização do repositório são posteriores.
