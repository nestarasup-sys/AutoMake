# GitHub e ChatGPT — recursos e método de trabalho para o AutoMake
**Pesquisa em 02/12/2026.** Conferir permissões e limites da conta antes de habilitar opções administrativas.

| Recurso | Para que serve no AutoMake | Escolha de uso |
| --- | --- | --- |
| Repositório Git, branches, tags, diffs, blame | Código e histórico reversível | `main` estável; branches por tarefa e tags semânticas `vX.Y.Z` |
| Issues, labels, milestones | Escopo com aceites, bugs, ordem de entrega | Backlog em Issues + gates `planning/marcos.json` |
| GitHub Projects (table/board/roadmap) | Mostrar começo, meio, fim e itens bloqueados | Usar view Roadmap quando habilitada pelo titular; não confundir com arquivo de plano |
| Pull requests, reviews, CODEOWNERS, checks | Verificar mudanças antes de incorporar | PR pequeno com checklist/testes e link para issue |
| GitHub Actions | Compilar Windows, testar Python, gerar vídeos, verificações automáticas | Já operacional; consolidar gates por tipo de alteração |
| Artifacts e cache | ZIPs transitórios de builds e logs | Só para prévias; expiram, não são distribuição durável |
| Releases e tags | Downloads permanentes de versões e changelogs | Destino do aplicativo Windows **quando pronto** |
| Dependabot | Alertar/abrir PRs de atualização de Actions e dependências Python | Habilitado por arquivo `.github/dependabot.yml` |
| CodeQL e Secret scanning | Buscar vulnerabilidades e credenciais publicadas | Habilitar setup CodeQL/alertas nas configurações se disponível; scan não prova ausência de falhas |
| Security advisories | Tratar vulnerabilidade sem divulgar detalhes na Issue | Política `SECURITY.md`; titular habilita private vulnerability reporting |
| Discussions | Perguntas gerais e colaboração pública | Ativar quando houver usuários/colaboradores; não usar para bugs executáveis |
| Wiki, Pages | Guias e página de download | Primeiro documentação versionada no repo; Pages só após beta |
| GitHub Packages / GHCR | Pacotes e imagens de ferramentas | Opcional para ferramentas de build; **não** usar registry como distribuidor primário de EXE |
| Codespaces / devcontainers | Ambiente de programação em nuvem | Não é substituto de CI Windows/MSVC nem teste Ryzen/Radeon; custo/quota deve ser avaliado |
| Git LFS | Grandes arquivos binários versionados | Evitar para modelos pesados; usar fixtures mínimas, Releases/assets externos com licença |
| Actions API, REST/GraphQL, webhooks | Buscar status, criar issues, PRs e automações | Usar via conector GitHub quando autorizado, sem tokens no código |
| Copilot/Codex/ChatGPT | Revisão e desenvolvimento assistido por IA | ChatGPT pesquisa/organiza, Codex é recomendado para alterações maiores e testes PR quando disponível, CI verifica |

**GitHub Actions:** a documentação oficial informa que runners standard hospedados pelo GitHub em repositórios públicos são gratuitos; isso **não elimina** limites de armazenamento, retenção, outros serviços, abuso e políticas. Evitar builds redundantes e publicar ZIP apenas quando necessário.

## Processo mais eficaz para trabalhar com ChatGPT
1. Na nova conversa, abrir `AGENTS.md` e `handoff/CONTEXTO_SUCESSAO.md`, consultar `docs/STATUS.md` e a última execução Actions.
2. Escolher **uma issue P0** pelo caminho crítico da release. Não baixar ferramentas só pelo número.
3. Descrever contrato/aceite antes de editar. Implementar em branch curta/PR quando possível.
4. Usar ferramentas conectadas para ler/escrever GitHub nesta sessão; confirmar commit/head antes de afirmar publicação. Codex, quando disponível, executa alterações multi-arquivo e testes num ambiente de código.
5. Checar compilação **Windows**, testes Python, crash, segurança e licenças; observar diferença entre CI headless e uso manual no PC.
6. Registrar commit, resultado, bloqueio e próximo comando no handoff, nunca afirmar que uma automação ou trabalho em background existe sem configurá-la.

**Observação sobre produto OpenAI:** a documentação geral do aplicativo GitHub do ChatGPT descreve acesso de leitura e recomenda Codex para programar/enviar código; nesta conversa, a integração disponível efetivamente oferece operações GitHub de escrita e já foi usada. A superfície de ferramentas e permissões pode variar por experiência/conta. ChatGPT Work pode executar tarefas multi-etapas e, em contas elegíveis, ações ligadas a eventos; não presumir disponibilidade nem criar agendamento sem necessidade.

## O que evitar
- Fork inteiro de Shotcut/Kdenlive apenas para importar a UI: manutenção grande e licenças copyleft.
- Embutir 21 bibliotecas ao mesmo tempo, gastar CI com builds redundantes ou declarar um programa pronto só porque gerou MP4 sintético.
- Tokens no repositório, execução de código de JSON da IA, upload de arquivos pessoais, modelos/vozes sem licença.
- Prometer `v1.0.0` sem teste em Windows real, runtime legal completo e fluxo de documentário.

## Fontes oficiais
- [GitHub Projects](https://docs.github.com/en/issues/planning-and-tracking-with-projects/learning-about-projects/about-projects)
- [GitHub Actions e cobrança](https://docs.github.com/en/actions/concepts/billing-and-usage)
- [GitHub Releases](https://docs.github.com/en/repositories/releasing-projects-on-github/about-releases)
- [Dependabot](https://docs.github.com/en/code-security/concepts/supply-chain-security/about-the-dependabot-yml-file)
- [CodeQL](https://docs.github.com/en/code-security/concepts/code-scanning/codeql/codeql-code-scanning)
- [Segurança e vulnerabilidades](https://docs.github.com/en/code-security/concepts/vulnerability-reporting-and-management/repository-security-advisories)
- [Github issues forms](https://docs.github.com/en/communities/using-templates-to-encourage-useful-issues-and-pull-requests/syntax-for-issue-forms)
- [ChatGPT e GitHub](https://help.openai.com/en/articles/11145903-connecting-github-to-chatgpt)
- [Notas ChatGPT e Codex](https://help.openai.com/en/articles/6825453-chatgpt-release-notes)

## Evidência de segurança nesta rodada

O workflow [CodeQL Python 46842917119](https://github.com/nestarasup-sys/AutoMake/actions/runs/46842917119) concluiu com sucesso. Código C++ ainda demanda configuração/análise CodeQL específica. O projeto tem licença MIT reconhecida pela API GitHub e um pipeline Windows de prévia aprovado em [46842605620](https://github.com/nestarasup-sys/AutoMake/actions/runs/46842605620).
