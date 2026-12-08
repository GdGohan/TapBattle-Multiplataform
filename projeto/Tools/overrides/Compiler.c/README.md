# Compiler_new: construtor da superclasse GameData

O Java chama implicitamente o construtor `GameData()` quando cria `Compiler extends GameData`. O `j2c.py` atual gera `Compiler_new()` sem inicializar esses campos herdados. No modo Dump PC, `GameData_InitFromFolder()` grava o primeiro `000.cnv` em `self->data[TYPE_CNV]` e o processo sofre SIGSEGV porque `data` é nulo. Inicializar no override o mesmo estado que `GameData_new()` prepara (arrays, listas e valores padrão) reproduz o comportamento Java e mantém `GameData_Dispose()` seguro.

Este override precisa ser aplicado após cada regeneração J2C. A regressão `HOST_TEST_COMPILER_INIT=1` no harness host verifica que o array e as listas herdadas existem.
