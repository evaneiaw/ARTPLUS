concat = open(r'H:\Desktop\ArtPlus\rag\evidence\F-011\ghidra\_pseudocode_concat.txt', encoding='utf-8').read()
header = '''---
modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
id_evidencia: GHIDRA-DocumentAutomationEngine-pseudocode
confianca: media
---

# Pseudocodigo (Ghidra Decompiler) - DocumentAutomationEngine.dll (v24.03.10017)

Fonte: projeto Ghidra 12.2 `F011_DAE`, programa `/DocumentAutomationEngine.dll`, script `DecompileF011.java`, log `tools/ghidra_analysis/f011_decompile.log`. 15 funcoes exportadas/decompliadas. Enderecos sao VAs (ImageBase 0x180000000).

Leitura de escopo:
- `AutomationEngineModule::Create` retorna `unique_ptr<ArtDoc::Module>` (factory).
- `RegisterWorkflowCategory` registra a categoria de variaveis de workflow.
- `Connect` (2 e 4 params) estabelece a conexao com o Automation Engine (proxy/identity provider).
- `GetWorkflows` / `GetWorkflowParameters` / `LoadWorkflowVariables` consomem workflows do servidor.
- `SetJobID` / `SetTaskID` associam job/task ao contexto.
- `SyncResources` sincroniza recursos (jobs/produtos) servidor <-> cache.
- Nao ha funcao de gravacao/replay de Action List neste modulo (ver DocumentAutomationEngine_GHIDRA.md).

---
'''
open(r'H:\Desktop\ArtPlus\rag\evidence\F-011\ghidra\DocumentAutomationEngine__pseudocode.md', 'w', encoding='utf-8').write(header + concat)
print('Written pseudocode.md')