# Configurações do GitHub ainda dependentes de ações do proprietário

Estas funções foram pesquisadas e decididas, mas o conector desta sessão não disponibiliza todas as operações administrativas. **Não afirmar que estão ativadas** antes de conferir na interface do GitHub. Nenhuma requer criar um token e enviá-lo ao ChatGPT.

## GitHub Project — quadro visual de começo/meio/fim
Perfil GitHub → **Projects** → **New project** → escolher **Roadmap**; nome `AutoMake — Entrega 1.0`. Criar colunas/status `Backlog`, `Em execução`, `Bloqueado`, `Em validação`, `Concluído`; importar/associar Issues #7 a #11 e antigas #1 a #6. Campos recomendados: `Fase (F0–F4)`, `Prioridade (P0–P2)`, `Evidência CI`, `Bloqueio`, `Responsável`.

**Fonte dos gates não depende do Project UI:** `planning/marcos.json` + `tools/release_health.py`. Se a ferramenta de conexão não puder criar um Project, os Issues e o plano continuam válidos.

## Proteção da branch main
No repositório → **Settings → Rules → Rulesets → New branch ruleset**. Aplicar `main`: bloquear force push e deleção; exigir checks Windows e Python **somente após confirmar nomes e estabilidade dos jobs**; PR recomendado. Como o repositório tem um mantenedor principal, não exigir 2 reviews obrigatórios sem colaboradores, senão o fluxo pode travar. Confirmar permissões e suporte da conta.

## Segurança
Em **Settings → Security** (nomes podem variar):
- Habilitar **Dependabot alerts** e **Dependabot security updates** quando disponíveis. Já existe `.github/dependabot.yml` para PRs de versões de Python e Actions.
- Verificar **Code scanning**. O workflow `CodeQL - auditoria de Python` já analisa Python; evitar duplicar o mesmo scan Python com default setup. Avaliar CodeQL **C++** com build Qt/MSVC numa etapa posterior.
- Habilitar **Private vulnerability reporting** para permitir avisos privados. `SECURITY.md` define política alternativa sem divulgar detalhes sensíveis.

## Comunidade
Em **Settings → General → Features → Discussions**, ativar quando houver usuários/testadores. Agora `CONTRIBUTING.md`, `SECURITY.md`, templates de bug/feature e PR já existem. Issues para bugs, Discussions para perguntas sem requisito de correção.

## Releases
Não criar tag `v1.0.0` antes de cumprir todos os gates. Para testes, usar **Actions → Preparar prévia Windows (manual)**; para distribuição durável, publicar pre-release em **Releases** depois de empacotar o MLT legalmente e testar em Windows limpo. Releases incluem notas, ZIP, SHA-256, licença e guia.

## Custos e permissões
Standard GitHub-hosted runners de Actions em repositórios públicos são gratuitos segundo GitHub Docs, mas armazenamento, políticas e serviços extras têm regras específicas. Codespaces/Copilot/serviços pagos não são requisitos do AutoMake. Não salvar tokens ou secrets em issues, logs, documentação ou YAML.

Fontes: [GitHub Projects](https://docs.github.com/en/issues/planning-and-tracking-with-projects/learning-about-projects/about-projects), [Rulesets](https://docs.github.com/en/repositories/configuring-branches-and-merges-in-your-repository/managing-rulesets), [Code scanning](https://docs.github.com/en/code-security/concepts/code-scanning/codeql/codeql-code-scanning), [Private vulnerability reporting](https://docs.github.com/en/code-security/how-tos/report-and-fix-vulnerabilities/configure-vulnerability-reporting/configure-for-a-repository), [Releases](https://docs.github.com/en/repositories/releasing-projects-on-github/about-releases).
