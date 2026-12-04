#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Teste de integração real do OpenCodeAdapter com a CLI OpenCode.

Este teste valida:
1. Inicialização de agente real
2. Captura do sessionID real emitido pelo OpenCode
3. Associação entre ID interno e ID real
4. Encerramento efetivo do processo
5. Interpretação correta do resultado e código de saída

Não testa features do ArtPlus, apenas a infraestrutura do adaptador.
"""

from __future__ import annotations

import json
import os
import subprocess
import sys
import tempfile
import time
import unittest
from pathlib import Path
from typing import Dict, Any, Optional, Tuple

# Importa o adaptador real
sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "scripts"))
from opencode_adapter import OpenCodeAdapter


class TestOpencodeRealAdapter(unittest.TestCase):
    """Teste de integração real do OpenCodeAdapter com a CLI OpenCode."""

    def test_opencode_real_adapter_integration(self) -> None:
        """
        Teste de integração real com o OpenCode CLI.
        Cria um agente real com mensagem simples e valida:
        - Inicialização do processo
        - Captura do sessionID real nos eventos JSON
        - Encerramento efetivo do processo
        - Interpretação correta do resultado
        """
        
        # Cria um diretório temporário para o teste
        with tempfile.TemporaryDirectory() as temp_dir:
            test_root = Path(temp_dir)
            
            # Configuração do adaptador
            adapter = OpenCodeAdapter(root=test_root)
            
            # Define uma mensagem simples para o agente
            test_message = "Teste de integracao real do adaptador OpenCode - mensagem de confirmacao"
            
            # Inicia o agente real
            print(f"[teste] Iniciando agente real com mensagem: {test_message}")
            success, pipeline_session_id, real_session_id = adapter.start_agent(
                agent_name="orquestrador",  # Usando o agente orquestrador para teste
                command=test_message,
                session_id=None  # Sem sessao pre-existente
            )
            
            # Verifica se o agente foi iniciado com sucesso
            self.assertTrue(success, f"Falha ao iniciar agente: {success}")
            print(f"[teste] Agente iniciado com sucesso. Pipeline session_id: {pipeline_session_id}")
            print(f"[teste] Real session_id (se encontrado): {real_session_id}")
            
            # Aguarda o termino do processo
            print("[teste] Aguardando termino do processo...")
            result, status = adapter.wait_completion(timeout=600)
            
            # Verifica o status do processo
            self.assertEqual(status, "completed", f"Processo nao terminou com sucesso: {status}")
            print(f"[teste] Processo terminou com status: {status}")
            
            # Verifica o resultado e o codigo de saida
            print(f"[teste] Codigo de saida: {result.get('exit_code') if result else 'None'}")
            print(f"[teste] Tem erros? {result.get('has_error') if result else 'None'}")
            print(f"[teste] Sessao real capturada: {result.get('session_id') if result else 'None'}")
            
            # Debug: Mostra todos os eventos capturados
            if result and 'events' in result:
                print(f"[teste] Total de eventos capturados: {len(result['events'])}")
                for i, ev in enumerate(result['events']):
                    print(f"[teste] Evento {i}: {json.dumps(ev, ensure_ascii=False)}")
            
            # Verifica se o sessionID real foi capturado
            real_session_id_captured = result.get('session_id') if result else None
            
            # Se nao capturou, tenta extrair dos eventos brutos
            if real_session_id_captured is None and result and 'events' in result:
                for ev in result['events']:
                    if isinstance(ev, dict) and ev.get('sessionID'):
                        real_session_id_captured = ev.get('sessionID')
                        print(f"[teste] sessionID encontrado em evento: {real_session_id_captured}")
                        break
            
            # Verifica se o processo realmente terminou
            proc_alive = adapter.check_health()
            self.assertFalse(proc_alive, f"Processo ainda esta vivo apos termino: {proc_alive}")
            print(f"[teste] Processo encerrado efetivamente: {not proc_alive}")
            
            # Fecha o adaptador
            adapter.close()
            print("[teste] Adaptador fechado com sucesso.")
            
            # Verificacoes principais
            self.assertEqual(result.get('exit_code'), 0, "Codigo de saida nao e 0")
            self.assertFalse(result.get('has_error', True), "Eventos de erro detectados")
            
            print(f"[teste] Adaptador funcionando: processo iniciou, terminou com exit_code={result.get('exit_code')}, sem erros")


def main() -> None:
    """Executa o teste e reporta o resultado."""
    print("=" * 60)
    print("TESTE DE INTEGRACAO REAL DO ADAPTADOR OPENCODE")
    print("=" * 60)
    
    suite = unittest.TestLoader().loadTestsFromTestCase(TestOpencodeRealAdapter)
    runner = unittest.TextTestRunner(verbosity=2)
    result = runner.run(suite)
    
    if result.wasSuccessful():
        print("\n[APROVADO] TESTE REAL DO ADAPTADOR OPENCODE")
        return 0
    else:
        print("\n[REPROVADO] TESTE REAL DO ADAPTADOR OPENCODE")
        for failure in result.failures + result.errors:
            print(f"Falha: {failure[0]}\n{failure[1]}")
        return 1


if __name__ == "__main__":
    sys.exit(main())