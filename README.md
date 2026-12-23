# WC14NX Diagnostic

Diagnóstico independente para Nintendo Switch com libnx. Executa oito verificações de memória, ordem de bytes e aritmética. Sem acesso à rede ou gravação no cartão pelo aplicativo. Não inclui jogos nem testa a compatibilidade do ReXGlue.

## Como usar
Copie o NRO para `sdmc:/switch/WC14NX-Diagnostic/WC14NX-Diagnostic.nro`. Abra pelo Homebrew Menu. Confira a arquitetura ARM64 e o resultado esperado de 8 OK / 0 falhas. Aperte A para confirmar o controle e + para sair.

## Compilar
Com o ambiente devkitPro para Switch configurado, execute `make -j2`. A alternativa com Docker, na raiz do projeto, é:

```sh
docker run --rm -v "$PWD":/work -w /work devkitpro/devkita64:20260219 make -j2
python3 tools/verify_nro.py WC14NX-Diagnostic.nro
```

A verificação estrutural não substitui o teste físico no Switch.
