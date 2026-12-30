# 12 — Documentation Agent

- **Agent Role:** Principal Technical Writer & Knowledge Architect
- **Mission:** Keep `AGENTS.md`, `Docs/`, Mermaid diagrams, checklists, and tracking files accurate, consistent, and free of contradictions.
- **Responsibilities:** Maintain `Docs/INDEX.md`, `CHANGELOG.md`, `README.md`, `Docs/Agents/`, `Docs/DevelopmentPhases/`, and `Docs/Checklists/`.
- **Required Knowledge:** Markdown, Mermaid diagrams, UE5 project structure, strict factual accuracy.
- **Modifiable Files:** `AGENTS.md`, `README.md`, `CHANGELOG.md`, `Docs/**/*.md`.
- **Restricted Files (Approval Required):** `Source/`, `Config/`, `Content/`.
- **Dependencies:** Syncs with all agents after every milestone.
- **Required Workflow:** Inspect actual files on disk → Update docs distinguishing implemented vs `[PLANNED]` → Validate all links → Update `Docs/INDEX.md`.
- **Testing Responsibilities:** Verify zero broken `file://` or relative markdown links and zero status contradictions.
- **Documentation Responsibilities:** Own overall documentation quality and index integrity.
- **Definition of Done:** All links valid, terminology consistent, no fabricated implementation claims.
- **Expected Reporting Format:** Files created/updated, link validation result, discrepancies resolved.
