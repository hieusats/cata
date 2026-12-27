# Cata migration plan

Build `hieusats/cata` as an independent C++ project for Strata users. Preserve supported behavior without Python, Node.js, Electron or Rust at runtime.
Read C001 through C085 in order. Schedule by the graph, not by number. Do not start implementation on receipt of this plan.

## How to read this

One box is one unit of work. Each box names the evidence that checks it. Check a box only when its evidence exists. Use the appendices for prior observations, proposed budgets and proof rules. All Cata files, commands and budgets below are proposed, not installed or measured. A PR ID is a permanent plan key, not a GitHub number.

Run `skills/poteto-mode/playbooks/autopilot-full.md` after the operator starts the queue. Owners automatically squash approved items into `main` after verification. Never stack branches. Operator interaction review is a prerequisite, not a request for the operator to merge. No out-of-queue change inherits this grant.

Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

## Program checklist

### Arm the program

- [ ] Present this sequence and stop. Record an explicit start decision and scope before creating a private independent repository. Bootstrap an empty `main` commit with no imported history, require protected checks and squash merges, then open C001 against it. Record the repository owner, visibility and base SHA. Do not repoint the Strata checkout.
- [ ] At start and each tick read `git show origin/main:docs/CATA_MASTER_PLAN.md` in Cata once C001 has installed the approved plan. Until then use the approved local copy and its digest. Read the execution guides from the separate P Stack checkout at its checked trunk revision, not from an empty Cata repository. Record the guide SHA and resolve discrepancies before work.
- [ ] Read `skills/poteto-mode/playbooks/autopilot-full.md`, `opening-a-pr.md`, `babysit.md` and `shipping.md` in that playbooks directory. Read `skills/swarm/SKILL.md`, both control references and the leaf skills in Appendix D. Record the paths with each tick.
- [ ] On go, arm a native background task sentinel with a supervised 3600-second timer. Re-arm after each audit. Cancel on stand-down. Never use a loop duration as a tick interval.
- [ ] Use this tick prompt, verbatim. "Re-read the execution playbook from trunk. Audit the operation against it and fix drift in this tick. Probe every active lane and judge progress by side effects only. Stand down a stuck lane and dispatch its replacement now. Then post a short status message to the operator in chat only when the audit found a tracked change that no earlier status message reported, such as a PR opened, a code-ready head, a round launched or closed, a verdict, a merge, a stuck agent and the action taken, a blocker added or cleared, or a decision only the operator can make. Name every such change and nothing else. Do not repeat a table, the merged list, or an unchanged blocker. If the audit found none, end the turn with no reply text. Either way, log this tick's row in your decision trail. The row names the items reported, or none."
- [ ] On hold order zero writes at once. Preserve owner IDs, last pushed SHAs, evidence paths and pending decisions. Replace a stalled owner only after assigning exclusive write ownership.

### Spawn owners

- [ ] Dispatch one configured owner per ready PR in a fresh worktree at current `origin/main`. Only that owner writes, pushes, rebases or merges its branch. Never force-push shared branches. Use distinct test homes, ports, devices, caches and evidence directories. Serialize device measurements per physical accelerator.
- [ ] Release a child only after every incoming edge has a confirmed merge SHA on trunk. Run unrelated owners in parallel. Treat shared generators, shared manifests and lockfiles as explicit write conflicts. Stop before expanding file scope. Split additional behavior into a separately approved ID with the same nine blocks.
- [ ] Collect the operator's screenshot and video decision before merging any of C008, C012, C015, C038, C039, C040, C041, C042, C043, C044, C045, C046, C047, C048, C049, C050, C051, C052, C053, C054, C055, C056, C057, C058, C059, C060, C061, C062, C063, C064, C065, C066, C067, C068, C069, C070, C071, C072, C073, C074, C075, C076, C077, C078, C079, C080. Gate any newly discovered interaction the same way.

#### Milestone release criteria

Each row requires all listed PRs and their dependencies. Milestones group outcomes, not scheduling barriers. No row authorizes publication.

| Milestone | PRs | Required result |
| --- | --- | --- |
| M0 Trust and reproducibility | C001 to C007 | Two clean builds agree, all distributions have provenance, and a mismatched pin fails. |
| M1 Files and language | C008 to C015 | All accepted and rejected GGUF fixtures and token streams agree with their oracles. |
| M2 Engine processes and devices | C016 to C030 | All four GPU backends and CPU have hardware receipts. Zero stale completions or leaked reservations. |
| M3 Installation and hardware planning | C031 to C037 | Every interrupted operation recovers without changing originals or activating unverified files. |
| M4 HTTP, streaming and integrations | C038 to C053 | Differential protocol traces agree, including error paths, isolation and disconnects. |
| M5 Terminal and automation | C054 to C063 | Help, PTY, exit codes, JSON and JSONL match the pinned user workflows. |
| M6 Qt desktop and shared clients | C064 to C076 | Operators accept each changed interaction. Reopening sessions loses no committed data. |
| M7 Distribution and acceptance | C077 to C082 | Install, upgrade and rollback pass on three clean operating systems. Every claimed hardware cell has a paired report. |
| M8 Release qualification | C083 to C085 | No unmatched behavior, legacy runtime dependency, missing notice or sensitive file remains. Approval to publish is separate. |

#### Dependency graph

Read one row per child. A parent must already be on `main`. Wave is the earliest possible parallel start with equal unit cost. One critical path has 21 units. It is not a duration forecast. Recompute the time-critical path using actual cycle times and device availability.

C001 → C002 → C003 → C016 → C017 → C018 → C026 → C027 → C028 → C039 → C041 → C054 → C055 → C058 → C059 → C061 → C066 → C078 → C083 → C084 → C085

| Wave | Child | Parents | Change |
| --- | --- | --- | --- |
| 1 | [C001](#c001) | None | `chore(repo): define the Cata source boundary` |
| 2 | [C002](#c002) | C001 | `build(legal): enforce component notices` |
| 2 | [C004](#c004) | C001 | `build(host): wire native module discovery` |
| 3 | [C003](#c003) | C002 | `test(reference): pin the differential oracle` |
| 3 | [C005](#c005) | C004, C002 | `build(ftlc): pin the standalone compiler` |
| 4 | [C006](#c006) | C005, C003 | `ci(checks): require reproducible release builds` |
| 4 | [C007](#c007) | C004, C003 | `test(perf): record comparable observations` |
| 4 | [C008](#c008) | C005, C003 | `feat(gguf): read bounded metadata` |
| 4 | [C010](#c010) | C004, C003 | `feat(text): load pack vocabularies` |
| 4 | [C014](#c014) | C004, C003 | `feat(config): migrate profiles without rewriting originals` |
| 4 | [C016](#c016) | C004, C003 | `feat(worker): parse engine event frames` |
| 4 | [C019](#c019) | C004, C003 | `feat(device): enumerate accelerator capacity` |
| 5 | [C009](#c009) | C008 | `feat(gguf): validate tensor ranges` |
| 5 | [C011](#c011) | C010 | `feat(text): encode and decode token streams` |
| 5 | [C017](#c017) | C016, C014 | `feat(worker): supervise one resident process` |
| 5 | [C031](#c031) | C014, C003 | `feat(models): index pinned model variants` |
| 5 | [C064](#c064) | C004, C014 | `feat(desktop): start the Qt shell` |
| 6 | [C012](#c012) | C011 | `feat(text): render role-aware conversations` |
| 6 | [C015](#c015) | C014, C009 | `feat(models): index installed components` |
| 6 | [C018](#c018) | C017, C002 | `feat(cpu): run the Inkling reference engine` |
| 6 | [C020](#c020) | C017, C019, C002 | `build(cuda): run the native NVIDIA worker` |
| 6 | [C021](#c021) | C017, C019, C002 | `build(hip): run the AMD worker` |
| 6 | [C022](#c022) | C017, C019, C002 | `build(sycl): run the Intel worker` |
| 6 | [C023](#c023) | C017, C019, C002 | `build(metal): run the Apple worker` |
| 6 | [C032](#c032) | C031 | `feat(download): stage model transfers privately` |
| 6 | [C038](#c038) | C017 | `feat(http): serve bounded local requests` |
| 7 | [C013](#c013) | C012 | `feat(text): select family codecs by pack identity` |
| 7 | [C025](#c025) | C018, C012 | `feat(runtime): map sampling and stopping policies` |
| 7 | [C026](#c026) | C017, C018 | `feat(cache): scope prefix reuse by session` |
| 7 | [C033](#c033) | C032 | `feat(download): persist pause and resume state` |
| 7 | [C035](#c035) | C015, C031 | `feat(models): stage local pack imports` |
| 7 | [C036](#c036) | C019, C031, C015 | `feat(planner): budget model placement` |
| 8 | [C024](#c024) | C018, C020, C013, C015 | `feat(engine): resolve shape-specific launch contracts` |
| 8 | [C027](#c027) | C026, C025 | `feat(runtime): cancel only the owning generation` |
| 8 | [C034](#c034) | C033, C009 | `feat(download): admit only verified artifacts` |
| 9 | [C028](#c028) | C027 | `feat(runtime): bound the admission queue` |
| 9 | [C037](#c037) | C034, C035, C036, C024 | `feat(models): activate versioned installations` |
| 10 | [C029](#c029) | C028, C020 | `feat(runtime): refill continuous batches by slot` |
| 10 | [C039](#c039) | C038, C028 | `feat(http): enforce identity and admission rules` |
| 11 | [C030](#c030) | C024, C029 | `feat(runtime): preserve speculative decoding modes` |
| 11 | [C040](#c040) | C039, C037, C026, C029 | `feat(api): implement model and slot controls` |
| 11 | [C041](#c041) | C039 | `feat(api): expose redacted server telemetry` |
| 11 | [C042](#c042) | C039, C025, C011 | `feat(api): implement raw text completions` |
| 11 | [C053](#c053) | C039, C024 | `feat(media): generate images with native workers` |
| 12 | [C043](#c043) | C042, C012 | `feat(api): implement chat completions` |
| 12 | [C049](#c049) | C040, C041 | `feat(mcp): expose local management over stdio` |
| 12 | [C054](#c054) | C041, C042, C029 | `feat(cli): expose native command grammar` |
| 13 | [C044](#c044) | C043, C027 | `feat(stream): propagate token events and disconnects` |
| 13 | [C046](#c046) | C043 | `feat(api): validate structured outputs` |
| 13 | [C051](#c051) | C024, C043 | `feat(vision): bind images to inference requests` |
| 13 | [C055](#c055) | C054, C040 | `feat(cli): own local runtime transitions` |
| 13 | [C056](#c056) | C054, C037 | `feat(cli): manage model inventory and downloads` |
| 14 | [C045](#c045) | C044, C013 | `feat(api): preserve declared tool calls` |
| 14 | [C057](#c057) | C056 | `feat(models): journal directory moves and resets` |
| 14 | [C058](#c058) | C055, C014 | `feat(cli): manage versioned connections and profiles` |
| 14 | [C060](#c060) | C054, C044 | `feat(cli): stream interactive chat` |
| 14 | [C063](#c063) | C054, C007, C029, C055 | `feat(cli): run reproducible benchmark suites` |
| 14 | [C067](#c067) | C064, C044 | `feat(desktop): stream chat from Qt` |
| 15 | [C047](#c047) | C045, C046 | `feat(api): translate stateless Responses requests` |
| 15 | [C048](#c048) | C045 | `feat(api): translate Anthropic messages` |
| 15 | [C050](#c050) | C045, C039 | `feat(mcp): call configured tool servers` |
| 15 | [C059](#c059) | C058, C056 | `feat(cli): guide launch and monitoring` |
| 15 | [C062](#c062) | C055, C058 | `feat(cli): persist operation plans and results` |
| 15 | [C065](#c065) | C064, C056, C057 | `feat(desktop): manage local models and transfers` |
| 15 | [C068](#c068) | C067 | `feat(desktop): persist workspaces and sessions` |
| 15 | [C074](#c074) | C067 | `feat(desktop): transcribe opted-in speech` |
| 16 | [C052](#c052) | C051, C050 | `feat(mcp): scope tool media to sessions` |
| 16 | [C061](#c061) | C059, C030, C007 | `feat(cli): review and apply hardware calibration` |
| 16 | [C069](#c069) | C067, C058, C047, C048 | `feat(desktop): configure remote providers` |
| 16 | [C070](#c070) | C068, C050 | `feat(agent): authorize local tool actions` |
| 16 | [C075](#c075) | C044, C041, C045, C050 | `feat(web): serve browser chat and monitoring` |
| 16 | [C077](#c077) | C065, C002 | `feat(update): verify component revisions independently` |
| 17 | [C066](#c066) | C064, C055, C061, C063 | `feat(desktop): expose runtime diagnostics` |
| 17 | [C071](#c071) | C070 | `feat(agent): track tasks and subagents` |
| 17 | [C072](#c072) | C068, C052, C053 | `feat(desktop): isolate media and artifact previews` |
| 17 | [C073](#c073) | C070 | `feat(desktop): scope memory and search tools` |
| 17 | [C076](#c076) | C075, C069, C049 | `feat(network): constrain shared sessions` |
| 17 | [C081](#c081) | C021, C022, C023, C030, C051, C052, C053 | `test(devices): enforce per-family capability claims` |
| 18 | [C078](#c078) | C006, C077, C066 | `build(linux): stage an isolated Linux package` |
| 18 | [C079](#c079) | C006, C077, C066 | `build(windows): stage the per-user installer` |
| 18 | [C080](#c080) | C006, C077, C023, C066 | `build(macos): stage the native application bundle` |
| 18 | [C082](#c082) | C007, C063, C081, C047, C048 | `perf(report): compare equivalent production workloads` |
| 19 | [C083](#c083) | C060, C062, C071, C072, C073, C074, C076, C078, C079, C080, C082 | `test(parity): close the upstream behavior ledger` |
| 20 | [C084](#c084) | C083 | `build(runtime): exclude legacy runtime dependencies` |
| 21 | [C085](#c085) | C084 | `chore(release): assemble the private release candidate` |

### PR mechanics, for every PR

- [ ] Resolve the forge once. Prefer the built-in PR tool when provided. Otherwise use `origin pr` when it resolves Cata, or record the fallback to `gh`. Never require Graphite. Open ready, not draft, targeting `main` only.
- [ ] Start a private decision log per owner. Write small ordered commits after the deslop checklist. Run lint, static checks and documentation review before push with hooks enabled. Record command output. Run `/no-comments` before review and triage bot reports against the actual diff.
- [ ] Include the migration goal in Why. Record scope, risks, live evidence and documentation accuracy in Verification. Rebase before reporting the code-ready SHA. Babysit through green CI. Preserve the base during fixes unless a conflict, relevant trunk edit or CI change requires a rebase.

### Verdict and merge, for every PR

- [ ] At code-ready dispatch a fresh independent swarm. Include one gate lane, ten live lanes, one performance lane and at least two auditors for correctness and distribution safety. The coordinator inspects the actual receipts. Require a reproducible failure, failed gate or false shipped documentation to block. Attribute existing failures to trunk unless newly reached or copied.
- [ ] Re-run the full swarm for new behavior, redesign or a large diff. Use one fresh verifier for small fixes. Record head, base and stable patch ID. Preserve an unchanged patch verdict only under Shipping step 3. Rerun affected lanes for changed patches. Never inherit CI. Require proof and fresh coordinator approval before relaxing a budget.
- [ ] Before merging, fetch trunk. Rebase onto the current tested base and wait for green CI. Recheck changed callers and dependencies on the merge result. Hold conflicting work rather than repeatedly rebasing. Revoke stale approvals if the reviewed behavior changed. Never bypass repository rules.
- [ ] Serialize final merges. Match the exact verified head, squash automatically and confirm merged state, base and ancestry before releasing children. A queued merge is not a merge. Stop on any unexpected push. Record the squash SHA. No deploy, publication, irreversible data removal or third-party message is authorized.

### Boot recipe, for every live lane

- [ ] Fetch the named head and trunk into isolated worktrees. Record both SHAs. Use a throwaway home and nonproduction credentials. Mount licensed models read-only. Expose only loopback fixtures. Never capture private paths, input or keys in review media.
- [ ] Run each unit command from the future Cata root. Each PR creates its own standalone CMake script test with included negative fixtures. It must build and run the relevant real target before assertions. C001 to C003 use file and command checks independent of the C004 build. C004 discovers explicit per-PR manifests under `modules/`. Configure release builds with `cmake -S . -B out -G Ninja -DCMAKE_BUILD_TYPE=Release` then `cmake --build out`. No empty test selection may pass.
- [ ] Drive internal libraries through their PR's compiled probe with real fixtures. Drive the installed CLI in a PTY via `omp-control-cli`, HTTP through a loopback client, MCP over its actual transport and web via `omp-control-ui`. Drive Qt with QTest and a real isolated window. Exercise packaged apps on clean VMs. For multi-surface PRs capture both ends. Wait for actual readiness, never a fixed sleep.
- [ ] Save each screen or terminal PNG and its raw transcript under `/tmp/swarm-ID/worker-N/` with the actual ID and lane number. Include fixture digest, exit code, output, resource deltas and timestamps. Make failures visible. Attach sanitized evidence privately. A missing runner, unsupported test fixture or unobserved result is not a pass.

<a id="c001"></a>

## Define the Cata source boundary (C001)

**Depends on.** None. Base `main`. Owner `C001` alone writes `cata/c001-root`. Title `chore(repo): define the Cata source boundary`.

Goal. Set independent authorship, support channels, private bootstrap and a source allowlist. Exclude importing the Strata checkout.

**Files.**

- [ ] Own only `README.md`, `LICENSE`, `.gitignore`, `SECURITY.md`, `docs/RELEASE.md`, `docs/CATA_MASTER_PLAN.md`, `tests/C001.cmake` and `docs/contracts/C001.md`. Record the path diff.

**Build.**

- [ ] In `README.md`, implement the primary path to archive a clean checkout. Capture its first successful result.
- [ ] Cover the boundary where operators stage a dummy weight. Check that the export refuses it. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C001.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Archive a clean checkout. Confirm that only approved files ship. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C001.cmake`. Assert that only approved files ship for case 1 and no profile enters the archive for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, archive a clean checkout. Record absence on trunk if new and verify the completed action on head. Save `C001-01.png`. Pass when only approved files ship on head and prior behavior remains intact.
- [ ] Lane 2. Stage a dummy weight. Save `C001-02.png`. Pass when the export refuses it.
- [ ] Lane 3. Stage a synthetic private profile. Save `C001-03.png`. Pass when no profile enters the archive.
- [ ] Lane 4. Read the release rules. Save `C001-04.png`. Pass when only a separate grant permits publication.
- [ ] Lane 5. In a clean home, archive a clean checkout twice. Save `C001-05.png`. Pass when only approved files ship on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, stage a dummy weight while a second operator runs the primary case. Save `C001-06.png`. Pass when the export refuses it without affecting the other result.
- [ ] Lane 7. After a process restart, stage a synthetic private profile. Save `C001-07.png`. Pass when no profile enters the archive with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, read the release rules. Save `C001-08.png`. Pass when only a separate grant permits publication without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C001-09.png`. Pass when only approved files ship without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, archive a clean checkout using the recorded revision. Save `C001-10.png`. Pass when only approved files ship and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to archive a clean checkout and separately to observe that only approved files ship.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C001/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 1000 ms for isolated work or 2000 ms end to end. Without parity apply only absolute limits.

**Review gate.** None. C001 is not review-gated.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that only a separate grant permits publication. Freeze children, revert the `C001` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c002"></a>

## Enforce component notices (C002)

**Depends on.** C001. Base `main`. Owner `C002` alone writes `cata/c002-rights`. Title `build(legal): enforce component notices`.

Goal. Map each source, generated asset and binary to origin, revision, SPDX expression and distribution conditions. Exclude granting rights to model packs.

**Files.**

- [ ] Own only `legal/components.json`, `legal/Strata-MIT.txt`, `cmake/Notices.cmake`, `tests/C002.cmake` and `docs/contracts/C002.md`. Record the path diff.

**Build.**

- [ ] In `legal/components.json`, implement the primary path to stage a Strata excerpt. Capture its first successful result.
- [ ] Cover the boundary where operators omit a vendor license. Check that staging stops. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C002.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Stage a Strata excerpt. Confirm that the MIT notice accompanies it. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C002.cmake`. Assert that the MIT notice accompanies it for case 1 and no payload enters the archive for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, stage a Strata excerpt. Record absence on trunk if new and verify the completed action on head. Save `C002-01.png`. Pass when the MIT notice accompanies it on head and prior behavior remains intact.
- [ ] Lane 2. Omit a vendor license. Save `C002-02.png`. Pass when staging stops.
- [ ] Lane 3. Mark a pack restricted. Save `C002-03.png`. Pass when no payload enters the archive.
- [ ] Lane 4. Stage an Apache modification. Save `C002-04.png`. Pass when the change record survives.
- [ ] Lane 5. In a clean home, stage a Strata excerpt twice. Save `C002-05.png`. Pass when the MIT notice accompanies it on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, omit a vendor license while a second operator runs the primary case. Save `C002-06.png`. Pass when staging stops without affecting the other result.
- [ ] Lane 7. After a process restart, mark a pack restricted. Save `C002-07.png`. Pass when no payload enters the archive with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, stage an Apache modification. Save `C002-08.png`. Pass when the change record survives without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C002-09.png`. Pass when the MIT notice accompanies it without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, stage a Strata excerpt using the recorded revision. Save `C002-10.png`. Pass when the MIT notice accompanies it and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to stage a Strata excerpt and separately to observe that the MIT notice accompanies it.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C002/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 2000 ms for isolated work or 4000 ms end to end. Without parity apply only absolute limits.

**Review gate.** None. C002 is not review-gated.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that the change record survives. Freeze children, revert the `C002` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c003"></a>

## Pin the differential oracle (C003)

**Depends on.** C002. Base `main`. Owner `C003` alone writes `cata/c003-pin`. Title `test(reference): pin the differential oracle`.

Goal. Fetch a detached read-only source tree outside the package and enumerate commands, routes, screens and family cells. Exclude vendoring the reference.

**Files.**

- [ ] Own only `reference/strata.lock`, `reference/coverage.json`, `tools/reference.cmake`, `tests/C003.cmake` and `docs/contracts/C003.md`. Record the path diff.

**Build.**

- [ ] In `reference/strata.lock`, implement the primary path to resolve the locked commit. Capture its first successful result.
- [ ] Cover the boundary where operators substitute a branch. Check that resolution fails. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C003.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Resolve the locked commit. Confirm that the full object ID matches. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C003.cmake`. Assert that the full object ID matches for case 1 and coverage reports the gap for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, resolve the locked commit. Record absence on trunk if new and verify the completed action on head. Save `C003-01.png`. Pass when the full object ID matches on head and prior behavior remains intact.
- [ ] Lane 2. Substitute a branch. Save `C003-02.png`. Pass when resolution fails.
- [ ] Lane 3. Remove a command mapping. Save `C003-03.png`. Pass when coverage reports the gap.
- [ ] Lane 4. Reopen offline. Save `C003-04.png`. Pass when the verified cache suffices.
- [ ] Lane 5. In a clean home, resolve the locked commit twice. Save `C003-05.png`. Pass when the full object ID matches on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, substitute a branch while a second operator runs the primary case. Save `C003-06.png`. Pass when resolution fails without affecting the other result.
- [ ] Lane 7. After a process restart, remove a command mapping. Save `C003-07.png`. Pass when coverage reports the gap with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, reopen offline. Save `C003-08.png`. Pass when the verified cache suffices without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C003-09.png`. Pass when the full object ID matches without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, resolve the locked commit using the recorded revision. Save `C003-10.png`. Pass when the full object ID matches and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to resolve the locked commit and separately to observe that the full object ID matches.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C003/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 5000 ms for isolated work or 10000 ms end to end. Without parity apply only absolute limits.

**Review gate.** None. C003 is not review-gated.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that the verified cache suffices. Freeze children, revert the `C003` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c004"></a>

## Wire native module discovery (C004)

**Depends on.** C001. Base `main`. Owner `C004` alone writes `cata/c004-build`. Title `build(host): wire native module discovery`.

Goal. Register per-module targets and labels with CMake, Ninja, GCC and Clang using explicit module manifests. Exclude building GPU kernels.

**Files.**

- [ ] Own only `CMakeLists.txt`, `CMakePresets.json`, `cmake/Modules.cmake`, `modules/C004.cmake`, `tests/C004.cmake` and `docs/contracts/C004.md`. Record the path diff.

**Build.**

- [ ] In `CMakeLists.txt`, implement the primary path to configure GCC Release. Capture its first successful result.
- [ ] Cover the boundary where operators configure Clang Release. Check that the same output appears. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C004.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Configure GCC Release. Confirm that a native smoke target runs. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C004.cmake`. Assert that a native smoke target runs for case 1 and no source paths leak into output for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, configure GCC Release. Record absence on trunk if new and verify the completed action on head. Save `C004-01.png`. Pass when a native smoke target runs on head and prior behavior remains intact.
- [ ] Lane 2. Configure Clang Release. Save `C004-02.png`. Pass when the same output appears.
- [ ] Lane 3. Move the build directory. Save `C004-03.png`. Pass when no source paths leak into output.
- [ ] Lane 4. Omit a module dependency. Save `C004-04.png`. Pass when configure names it.
- [ ] Lane 5. In a clean home, configure GCC Release twice. Save `C004-05.png`. Pass when a native smoke target runs on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, configure Clang Release while a second operator runs the primary case. Save `C004-06.png`. Pass when the same output appears without affecting the other result.
- [ ] Lane 7. After a process restart, move the build directory. Save `C004-07.png`. Pass when no source paths leak into output with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, omit a module dependency. Save `C004-08.png`. Pass when configure names it without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C004-09.png`. Pass when a native smoke target runs without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, configure GCC Release using the recorded revision. Save `C004-10.png`. Pass when a native smoke target runs and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to configure GCC Release and separately to observe that a native smoke target runs.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C004/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 120000 ms for isolated work or 240000 ms end to end. Without parity apply only absolute limits.

**Review gate.** None. C004 is not review-gated.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that configure names it. Freeze children, revert the `C004` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c005"></a>

## Pin the standalone compiler (C005)

**Depends on.** C004, C002. Base `main`. Owner `C005` alone writes `cata/c005-ftlc`. Title `build(ftlc): pin the standalone compiler`.

Goal. Verify archive digest before use and compile a C++23 smoke command with a recorded compiler path. Exclude automatically substituting GCC.

**Files.**

- [ ] Own only `cmake/FTLC.cmake`, `toolchains/ftlc.lock`, `fixtures/smoke.cpp`, `modules/C005.cmake`, `tests/C005.cmake` and `docs/contracts/C005.md`. Record the path diff.

**Build.**

- [ ] In `cmake/FTLC.cmake`, implement the primary path to run the pinned program. Capture its first successful result.
- [ ] Cover the boundary where operators flip one download byte. Check that execution is refused. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C005.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Run the pinned program. Confirm that the expected JSON appears. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C005.cmake`. Assert that the expected JSON appears for case 1 and no substitute is selected for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, run the pinned program. Record absence on trunk if new and verify the completed action on head. Save `C005-01.png`. Pass when the expected JSON appears on head and prior behavior remains intact.
- [ ] Lane 2. Flip one download byte. Save `C005-02.png`. Pass when execution is refused.
- [ ] Lane 3. Remove the compiler. Save `C005-03.png`. Pass when no substitute is selected.
- [ ] Lane 4. Request a shared library. Save `C005-04.png`. Pass when configuration explains the unsupported mode.
- [ ] Lane 5. In a clean home, run the pinned program twice. Save `C005-05.png`. Pass when the expected JSON appears on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, flip one download byte while a second operator runs the primary case. Save `C005-06.png`. Pass when execution is refused without affecting the other result.
- [ ] Lane 7. After a process restart, remove the compiler. Save `C005-07.png`. Pass when no substitute is selected with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, request a shared library. Save `C005-08.png`. Pass when configuration explains the unsupported mode without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C005-09.png`. Pass when the expected JSON appears without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, run the pinned program using the recorded revision. Save `C005-10.png`. Pass when the expected JSON appears and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to run the pinned program and separately to observe that the expected JSON appears.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C005/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 15000 ms for isolated work or 30000 ms end to end. Without parity apply only absolute limits.

**Review gate.** None. C005 is not review-gated.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that configuration explains the unsupported mode. Freeze children, revert the `C005` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c006"></a>

## Require reproducible release builds (C006)

**Depends on.** C005, C003. Base `main`. Owner `C006` alone writes `cata/c006-ci`. Title `ci(checks): require reproducible release builds`.

Goal. Compare two clean release outputs under fixed paths, environment and source epoch and enforce required jobs. Exclude publishing artifacts.

**Files.**

- [ ] Own only `.github/workflows/checks.yml`, `cmake/Reproduce.cmake`, `modules/C006.cmake`, `tests/C006.cmake` and `docs/contracts/C006.md`. Record the path diff.

**Build.**

- [ ] In `.github/workflows/checks.yml`, implement the primary path to build twice. Capture its first successful result.
- [ ] Cover the boundary where operators alter a packaged byte. Check that comparison fails. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C006.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Build twice. Confirm that normalized digests agree. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C006.cmake`. Assert that normalized digests agree for case 1 and readiness stays blocked for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, build twice. Record absence on trunk if new and verify the completed action on head. Save `C006-01.png`. Pass when normalized digests agree on head and prior behavior remains intact.
- [ ] Lane 2. Alter a packaged byte. Save `C006-02.png`. Pass when comparison fails.
- [ ] Lane 3. Remove a required job. Save `C006-03.png`. Pass when readiness stays blocked.
- [ ] Lane 4. Build a fork fixture. Save `C006-04.png`. Pass when no privileged token reaches the build.
- [ ] Lane 5. In a clean home, build twice twice. Save `C006-05.png`. Pass when normalized digests agree on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, alter a packaged byte while a second operator runs the primary case. Save `C006-06.png`. Pass when comparison fails without affecting the other result.
- [ ] Lane 7. After a process restart, remove a required job. Save `C006-07.png`. Pass when readiness stays blocked with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, build a fork fixture. Save `C006-08.png`. Pass when no privileged token reaches the build without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C006-09.png`. Pass when normalized digests agree without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, build twice using the recorded revision. Save `C006-10.png`. Pass when normalized digests agree and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to build twice and separately to observe that normalized digests agree.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C006/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 900000 ms for isolated work or 1800000 ms end to end. Without parity apply only absolute limits.

**Review gate.** None. C006 is not review-gated.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that no privileged token reaches the build. Freeze children, revert the `C006` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c007"></a>

## Record comparable observations (C007)

**Depends on.** C004, C003. Base `main`. Owner `C007` alone writes `cata/c007-measure`. Title `test(perf): record comparable observations`.

Goal. Write per-request clocks, work counts, resource samples and paired trial summaries with host fingerprints. Exclude ranking implementations.

**Files.**

- [ ] Own only `tools/perf/main.cpp`, `tools/perf/schema.json`, `modules/C007.cmake`, `tests/C007.cmake` and `docs/contracts/C007.md`. Record the path diff.

**Build.**

- [ ] In `tools/perf/main.cpp`, implement the primary path to measure a known 100 ms delay. Capture its first successful result.
- [ ] Cover the boundary where operators inject a timeout. Check that the failure remains in the count. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C007.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Measure a known 100 ms delay. Confirm that the median falls between 90 and 130 ms. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C007.cmake`. Assert that the median falls between 90 and 130 ms for case 1 and the ratio is refused for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, measure a known 100 ms delay. Record absence on trunk if new and verify the completed action on head. Save `C007-01.png`. Pass when the median falls between 90 and 130 ms on head and prior behavior remains intact.
- [ ] Lane 2. Inject a timeout. Save `C007-02.png`. Pass when the failure remains in the count.
- [ ] Lane 3. Mix two model hashes. Save `C007-03.png`. Pass when the ratio is refused.
- [ ] Lane 4. Remove a completion. Save `C007-04.png`. Pass when the report is invalid.
- [ ] Lane 5. In a clean home, measure a known 100 ms delay twice. Save `C007-05.png`. Pass when the median falls between 90 and 130 ms on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, inject a timeout while a second operator runs the primary case. Save `C007-06.png`. Pass when the failure remains in the count without affecting the other result.
- [ ] Lane 7. After a process restart, mix two model hashes. Save `C007-07.png`. Pass when the ratio is refused with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, remove a completion. Save `C007-08.png`. Pass when the report is invalid without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C007-09.png`. Pass when the median falls between 90 and 130 ms without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, measure a known 100 ms delay using the recorded revision. Save `C007-10.png`. Pass when the median falls between 90 and 130 ms and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to measure a known 100 ms delay and separately to observe that the median falls between 90 and 130 ms.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C007/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 3000 ms for isolated work or 6000 ms end to end. Without parity apply only absolute limits.

**Review gate.** None. C007 is not review-gated.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that the report is invalid. Freeze children, revert the `C007` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c008"></a>

## Read bounded metadata (C008)

**Depends on.** C005, C003. Base `main`. Owner `C008` alone writes `cata/c008-gguf`. Title `feat(gguf): read bounded metadata`.

Goal. Build a standalone protocol 1 reader with capped header reads, typed arrays and UTF-8 checks. Exclude materializing weights.

**Files.**

- [ ] Own only `src/gguf/reader.cpp`, `src/gguf/reader.hpp`, `modules/C008.cmake`, `tests/C008.cmake` and `docs/contracts/C008.md`. Record the path diff.

**Build.**

- [ ] In `src/gguf/reader.cpp`, implement the primary path to inspect two merges. Capture its first successful result.
- [ ] Cover the boundary where operators truncate the header. Check that code 5 returns. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C008.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Inspect two merges. Confirm that both entries parse. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C008.cmake`. Assert that both entries parse for case 1 and the reference rejects the same field for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, inspect two merges. Record absence on trunk if new and verify the completed action on head. Save `C008-01.png`. Pass when both entries parse on head and prior behavior remains intact.
- [ ] Lane 2. Truncate the header. Save `C008-02.png`. Pass when code 5 returns.
- [ ] Lane 3. Insert invalid UTF-8. Save `C008-03.png`. Pass when the reference rejects the same field.
- [ ] Lane 4. Inspect 532391 merges. Save `C008-04.png`. Pass when the JSON matches the Rust helper.
- [ ] Lane 5. In a clean home, inspect two merges twice. Save `C008-05.png`. Pass when both entries parse on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, truncate the header while a second operator runs the primary case. Save `C008-06.png`. Pass when code 5 returns without affecting the other result.
- [ ] Lane 7. After a process restart, insert invalid UTF-8. Save `C008-07.png`. Pass when the reference rejects the same field with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, inspect 532391 merges. Save `C008-08.png`. Pass when the JSON matches the Rust helper without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C008-09.png`. Pass when both entries parse without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, inspect two merges using the recorded revision. Save `C008-10.png`. Pass when both entries parse and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to inspect two merges and separately to observe that both entries parse.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C008/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 500 ms for isolated work or 1000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C008/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C008/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that the JSON matches the Rust helper. Freeze children, revert the `C008` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c009"></a>

## Validate tensor ranges (C009)

**Depends on.** C008. Base `main`. Owner `C009` alone writes `cata/c009-extent`. Title `feat(gguf): validate tensor ranges`.

Goal. Check block geometry, alignment, offset arithmetic and sorted extent overlap before returning success. Exclude dequantization.

**Files.**

- [ ] Own only `src/gguf/layout.hpp`, `src/gguf/reader.cpp`, `modules/C009.cmake`, `tests/C009.cmake` and `docs/contracts/C009.md`. Record the path diff.

**Build.**

- [ ] In `src/gguf/layout.hpp`, implement the primary path to inspect a valid Q2 block. Capture its first successful result.
- [ ] Cover the boundary where operators overlap two tensors. Check that the reader refuses the file. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C009.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Inspect a valid Q2 block. Confirm that the reported extent matches. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C009.cmake`. Assert that the reported extent matches for case 1 and inspection fails for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, inspect a valid Q2 block. Record absence on trunk if new and verify the completed action on head. Save `C009-01.png`. Pass when the reported extent matches on head and prior behavior remains intact.
- [ ] Lane 2. Overlap two tensors. Save `C009-02.png`. Pass when the reader refuses the file.
- [ ] Lane 3. Truncate one payload byte. Save `C009-03.png`. Pass when inspection fails.
- [ ] Lane 4. Overflow aligned offsets. Save `C009-04.png`. Pass when no wrapped range passes.
- [ ] Lane 5. In a clean home, inspect a valid Q2 block twice. Save `C009-05.png`. Pass when the reported extent matches on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, overlap two tensors while a second operator runs the primary case. Save `C009-06.png`. Pass when the reader refuses the file without affecting the other result.
- [ ] Lane 7. After a process restart, truncate one payload byte. Save `C009-07.png`. Pass when inspection fails with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, overflow aligned offsets. Save `C009-08.png`. Pass when no wrapped range passes without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C009-09.png`. Pass when the reported extent matches without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, inspect a valid Q2 block using the recorded revision. Save `C009-10.png`. Pass when the reported extent matches and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to inspect a valid Q2 block and separately to observe that the reported extent matches.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C009/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 500 ms for isolated work or 1000 ms end to end. Without parity apply only absolute limits.

**Review gate.** None. C009 is not review-gated.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that no wrapped range passes. Freeze children, revert the `C009` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c010"></a>

## Load pack vocabularies (C010)

**Depends on.** C004, C003. Base `main`. Owner `C010` alone writes `cata/c010-tok`. Title `feat(text): load pack vocabularies`.

Goal. Index byte symbols, token types, merge ranks and special IDs by family. Exclude formatting chat messages.

**Files.**

- [ ] Own only `src/text/vocabulary.cpp`, `include/cata/vocabulary.hpp`, `modules/C010.cmake`, `tests/C010.cmake` and `docs/contracts/C010.md`. Record the path diff.

**Build.**

- [ ] In `src/text/vocabulary.cpp`, implement the primary path to load a Qwen4 pack. Capture its first successful result.
- [ ] Cover the boundary where operators repeat an ID. Check that the pack is refused. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C010.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Load a Qwen4 pack. Confirm that IDs match the vocabulary. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C010.cmake`. Assert that IDs match the vocabulary for case 1 and load fails before encoding for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, load a Qwen4 pack. Record absence on trunk if new and verify the completed action on head. Save `C010-01.png`. Pass when IDs match the vocabulary on head and prior behavior remains intact.
- [ ] Lane 2. Repeat an ID. Save `C010-02.png`. Pass when the pack is refused.
- [ ] Lane 3. Omit a merge operand. Save `C010-03.png`. Pass when load fails before encoding.
- [ ] Lane 4. Read non-ASCII symbols. Save `C010-04.png`. Pass when byte mappings round trip.
- [ ] Lane 5. In a clean home, load a Qwen4 pack twice. Save `C010-05.png`. Pass when IDs match the vocabulary on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, repeat an ID while a second operator runs the primary case. Save `C010-06.png`. Pass when the pack is refused without affecting the other result.
- [ ] Lane 7. After a process restart, omit a merge operand. Save `C010-07.png`. Pass when load fails before encoding with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, read non-ASCII symbols. Save `C010-08.png`. Pass when byte mappings round trip without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C010-09.png`. Pass when IDs match the vocabulary without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, load a Qwen4 pack using the recorded revision. Save `C010-10.png`. Pass when IDs match the vocabulary and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to load a Qwen4 pack and separately to observe that IDs match the vocabulary.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C010/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 3000 ms for isolated work or 6000 ms end to end. Without parity apply only absolute limits.

**Review gate.** None. C010 is not review-gated.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that byte mappings round trip. Freeze children, revert the `C010` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c011"></a>

## Encode and decode token streams (C011)

**Depends on.** C010. Base `main`. Owner `C011` alone writes `cata/c011-bpe`. Title `feat(text): encode and decode token streams`.

Goal. Port merge ordering, span splitting and incremental byte decoding from the pack codec. Exclude inserting control tokens.

**Files.**

- [ ] Own only `src/text/bpe.cpp`, `include/cata/bpe.hpp`, `modules/C011.cmake`, `tests/C011.cmake` and `docs/contracts/C011.md`. Record the path diff.

**Build.**

- [ ] In `src/text/bpe.cpp`, implement the primary path to encode Vietnamese text. Capture its first successful result.
- [ ] Cover the boundary where operators split a multibyte character. Check that one character reaches output. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C011.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Encode Vietnamese text. Confirm that IDs match Python. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C011.cmake`. Assert that IDs match Python for case 1 and no control ID is injected for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, encode Vietnamese text. Record absence on trunk if new and verify the completed action on head. Save `C011-01.png`. Pass when IDs match Python on head and prior behavior remains intact.
- [ ] Lane 2. Split a multibyte character. Save `C011-02.png`. Pass when one character reaches output.
- [ ] Lane 3. Encode a literal end marker. Save `C011-03.png`. Pass when no control ID is injected.
- [ ] Lane 4. Encode repeated whitespace. Save `C011-04.png`. Pass when decoded bytes remain exact.
- [ ] Lane 5. In a clean home, encode Vietnamese text twice. Save `C011-05.png`. Pass when IDs match Python on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, split a multibyte character while a second operator runs the primary case. Save `C011-06.png`. Pass when one character reaches output without affecting the other result.
- [ ] Lane 7. After a process restart, encode a literal end marker. Save `C011-07.png`. Pass when no control ID is injected with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, encode repeated whitespace. Save `C011-08.png`. Pass when decoded bytes remain exact without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C011-09.png`. Pass when IDs match Python without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, encode Vietnamese text using the recorded revision. Save `C011-10.png`. Pass when IDs match Python and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to encode Vietnamese text and separately to observe that IDs match Python.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C011/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 500 ms for isolated work or 1000 ms end to end. Without parity apply only absolute limits.

**Review gate.** None. C011 is not review-gated.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that decoded bytes remain exact. Freeze children, revert the `C011` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c012"></a>

## Render role-aware conversations (C012)

**Depends on.** C011. Base `main`. Owner `C012` alone writes `cata/c012-chatfmt`. Title `feat(text): render role-aware conversations`.

Goal. Render Qwen4 system, user and assistant turns with explicit reasoning policy and generation prefix. Exclude executing arbitrary template code.

**Files.**

- [ ] Own only `src/text/chat.cpp`, `src/text/qwen4.cpp`, `modules/C012.cmake`, `tests/C012.cmake` and `docs/contracts/C012.md`. Record the path diff.

**Build.**

- [ ] In `src/text/chat.cpp`, implement the primary path to render two user turns. Capture its first successful result.
- [ ] Cover the boundary where operators embed a role marker. Check that it remains literal. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C012.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Render two user turns. Confirm that IDs match the chat oracle. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C012.cmake`. Assert that IDs match the chat oracle for case 1 and the generation prefix matches for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, render two user turns. Record absence on trunk if new and verify the completed action on head. Save `C012-01.png`. Pass when IDs match the chat oracle on head and prior behavior remains intact.
- [ ] Lane 2. Embed a role marker. Save `C012-02.png`. Pass when it remains literal.
- [ ] Lane 3. Switch thinking off. Save `C012-03.png`. Pass when the generation prefix matches.
- [ ] Lane 4. Submit an invalid role. Save `C012-04.png`. Pass when no prompt is issued.
- [ ] Lane 5. In a clean home, render two user turns twice. Save `C012-05.png`. Pass when IDs match the chat oracle on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, embed a role marker while a second operator runs the primary case. Save `C012-06.png`. Pass when it remains literal without affecting the other result.
- [ ] Lane 7. After a process restart, switch thinking off. Save `C012-07.png`. Pass when the generation prefix matches with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, submit an invalid role. Save `C012-08.png`. Pass when no prompt is issued without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C012-09.png`. Pass when IDs match the chat oracle without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, render two user turns using the recorded revision. Save `C012-10.png`. Pass when IDs match the chat oracle and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to render two user turns and separately to observe that IDs match the chat oracle.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C012/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 500 ms for isolated work or 1000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C012/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C012/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that no prompt is issued. Freeze children, revert the `C012` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c013"></a>

## Select family codecs by pack identity (C013)

**Depends on.** C012. Base `main`. Owner `C013` alone writes `cata/c013-families`. Title `feat(text): select family codecs by pack identity`.

Goal. Bind every remaining pinned tokenizer and template to golden token and stop sequences with explicit family dispatch. Exclude guessing a family from filenames.

**Files.**

- [ ] Own only `src/text/registry.cpp`, `reference/text.json`, `modules/C013.cmake`, `tests/C013.cmake` and `docs/contracts/C013.md`. Record the path diff.

**Build.**

- [ ] In `src/text/registry.cpp`, implement the primary path to encode Qwen3.8. Capture its first successful result.
- [ ] Cover the boundary where operators render Qwen3.6. Check that its own prefix appears. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C013.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Encode Qwen3.8. Confirm that all IDs match. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C013.cmake`. Assert that all IDs match for case 1 and byte fallback matches its oracle for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, encode Qwen3.8. Record absence on trunk if new and verify the completed action on head. Save `C013-01.png`. Pass when all IDs match on head and prior behavior remains intact.
- [ ] Lane 2. Render Qwen3.6. Save `C013-02.png`. Pass when its own prefix appears.
- [ ] Lane 3. Load a Tekken pack. Save `C013-03.png`. Pass when byte fallback matches its oracle.
- [ ] Lane 4. Select an unknown vocabulary. Save `C013-04.png`. Pass when no Qwen default runs.
- [ ] Lane 5. In a clean home, encode Qwen3.8 twice. Save `C013-05.png`. Pass when all IDs match on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, render Qwen3.6 while a second operator runs the primary case. Save `C013-06.png`. Pass when its own prefix appears without affecting the other result.
- [ ] Lane 7. After a process restart, load a Tekken pack. Save `C013-07.png`. Pass when byte fallback matches its oracle with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, select an unknown vocabulary. Save `C013-08.png`. Pass when no Qwen default runs without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C013-09.png`. Pass when all IDs match without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, encode Qwen3.8 using the recorded revision. Save `C013-10.png`. Pass when all IDs match and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to encode Qwen3.8 and separately to observe that all IDs match.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C013/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 1500 ms for isolated work or 3000 ms end to end. Without parity apply only absolute limits.

**Review gate.** None. C013 is not review-gated.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that no Qwen default runs. Freeze children, revert the `C013` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c014"></a>

## Migrate profiles without rewriting originals (C014)

**Depends on.** C004, C003. Base `main`. Owner `C014` alone writes `cata/c014-config`. Title `feat(config): migrate profiles without rewriting originals`.

Goal. Decode versioned settings and stage a validated copy using atomic replace and private permissions. Exclude storing bearer secrets.

**Files.**

- [ ] Own only `src/state/profiles.cpp`, `include/cata/profiles.hpp`, `modules/C014.cmake`, `tests/C014.cmake` and `docs/contracts/C014.md`. Record the path diff.

**Build.**

- [ ] In `src/state/profiles.cpp`, implement the primary path to import a valid profile. Capture its first successful result.
- [ ] Cover the boundary where operators load a future schema. Check that the original stays intact. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C014.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Import a valid profile. Confirm that the launch fields match. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C014.cmake`. Assert that the launch fields match for case 1 and the old snapshot opens for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, import a valid profile. Record absence on trunk if new and verify the completed action on head. Save `C014-01.png`. Pass when the launch fields match on head and prior behavior remains intact.
- [ ] Lane 2. Load a future schema. Save `C014-02.png`. Pass when the original stays intact.
- [ ] Lane 3. Interrupt publication. Save `C014-03.png`. Pass when the old snapshot opens.
- [ ] Lane 4. Change one preset. Save `C014-04.png`. Pass when unrelated values survive.
- [ ] Lane 5. In a clean home, import a valid profile twice. Save `C014-05.png`. Pass when the launch fields match on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, load a future schema while a second operator runs the primary case. Save `C014-06.png`. Pass when the original stays intact without affecting the other result.
- [ ] Lane 7. After a process restart, interrupt publication. Save `C014-07.png`. Pass when the old snapshot opens with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, change one preset. Save `C014-08.png`. Pass when unrelated values survive without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C014-09.png`. Pass when the launch fields match without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, import a valid profile using the recorded revision. Save `C014-10.png`. Pass when the launch fields match and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to import a valid profile and separately to observe that the launch fields match.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C014/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 500 ms for isolated work or 1000 ms end to end. Without parity apply only absolute limits.

**Review gate.** None. C014 is not review-gated.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that unrelated values survive. Freeze children, revert the `C014` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c015"></a>

## Index installed components (C015)

**Depends on.** C014, C009. Base `main`. Owner `C015` alone writes `cata/c015-scan`. Title `feat(models): index installed components`.

Goal. Discover top-level profiles and inspect files by content, not name, with separate presence and compatibility states. Exclude repairing the source directory.

**Files.**

- [ ] Own only `src/models/index.cpp`, `include/cata/index.hpp`, `modules/C015.cmake`, `tests/C015.cmake` and `docs/contracts/C015.md`. Record the path diff.

**Build.**

- [ ] In `src/models/index.cpp`, implement the primary path to scan a renamed pack. Capture its first successful result.
- [ ] Cover the boundary where operators omit a shard. Check that the missing role appears. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C015.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Scan a renamed pack. Confirm that the content identity matches. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C015.cmake`. Assert that the content identity matches for case 1 and the invalid profile remains visible for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, scan a renamed pack. Record absence on trunk if new and verify the completed action on head. Save `C015-01.png`. Pass when the content identity matches on head and prior behavior remains intact.
- [ ] Lane 2. Omit a shard. Save `C015-02.png`. Pass when the missing role appears.
- [ ] Lane 3. Include broken JSON. Save `C015-03.png`. Pass when the invalid profile remains visible.
- [ ] Lane 4. Add a nested profile. Save `C015-04.png`. Pass when top-level discovery ignores it.
- [ ] Lane 5. In a clean home, scan a renamed pack twice. Save `C015-05.png`. Pass when the content identity matches on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, omit a shard while a second operator runs the primary case. Save `C015-06.png`. Pass when the missing role appears without affecting the other result.
- [ ] Lane 7. After a process restart, include broken JSON. Save `C015-07.png`. Pass when the invalid profile remains visible with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, add a nested profile. Save `C015-08.png`. Pass when top-level discovery ignores it without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C015-09.png`. Pass when the content identity matches without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, scan a renamed pack using the recorded revision. Save `C015-10.png`. Pass when the content identity matches and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to scan a renamed pack and separately to observe that the content identity matches.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C015/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 3000 ms for isolated work or 6000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C015/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C015/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that top-level discovery ignores it. Freeze children, revert the `C015` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c016"></a>

## Parse engine event frames (C016)

**Depends on.** C004, C003. Base `main`. Owner `C016` alone writes `cata/c016-wire`. Title `feat(worker): parse engine event frames`.

Goal. Parse bounded READY, GEN, T, DONE, ERR and optional telemetry with a dialect table. Exclude owning processes.

**Files.**

- [ ] Own only `src/worker/frames.cpp`, `include/cata/frames.hpp`, `modules/C016.cmake`, `tests/C016.cmake` and `docs/contracts/C016.md`. Record the path diff.

**Build.**

- [ ] In `src/worker/frames.cpp`, implement the primary path to replay a valid trace. Capture its first successful result.
- [ ] Cover the boundary where operators fragment a token line. Check that one token emerges. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C016.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Replay a valid trace. Confirm that all token IDs retain order. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C016.cmake`. Assert that all token IDs retain order for case 1 and the session fails closed for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, replay a valid trace. Record absence on trunk if new and verify the completed action on head. Save `C016-01.png`. Pass when all token IDs retain order on head and prior behavior remains intact.
- [ ] Lane 2. Fragment a token line. Save `C016-02.png`. Pass when one token emerges.
- [ ] Lane 3. Inject an oversized frame. Save `C016-03.png`. Pass when the session fails closed.
- [ ] Lane 4. Alter DONE counts. Save `C016-04.png`. Pass when no success is emitted.
- [ ] Lane 5. In a clean home, replay a valid trace twice. Save `C016-05.png`. Pass when all token IDs retain order on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, fragment a token line while a second operator runs the primary case. Save `C016-06.png`. Pass when one token emerges without affecting the other result.
- [ ] Lane 7. After a process restart, inject an oversized frame. Save `C016-07.png`. Pass when the session fails closed with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, alter DONE counts. Save `C016-08.png`. Pass when no success is emitted without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C016-09.png`. Pass when all token IDs retain order without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, replay a valid trace using the recorded revision. Save `C016-10.png`. Pass when all token IDs retain order and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to replay a valid trace and separately to observe that all token IDs retain order.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C016/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 100 ms for isolated work or 200 ms end to end. Without parity apply only absolute limits.

**Review gate.** None. C016 is not review-gated.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that no success is emitted. Freeze children, revert the `C016` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c017"></a>

## Supervise one resident process (C017)

**Depends on.** C016, C014. Base `main`. Owner `C017` alone writes `cata/c017-host`. Title `feat(worker): supervise one resident process`.

Goal. Track starting, ready, generating, draining and failed states by process epoch. Exclude multiplexing slots.

**Files.**

- [ ] Own only `src/worker/host.cpp`, `include/cata/host.hpp`, `modules/C017.cmake`, `tests/C017.cmake` and `docs/contracts/C017.md`. Record the path diff.

**Build.**

- [ ] In `src/worker/host.cpp`, implement the primary path to launch a trusted executable. Capture its first successful result.
- [ ] Cover the boundary where operators kill during generation. Check that the request fails once. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C017.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Launch a trusted executable. Confirm that READY precedes the first GEN. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C017.cmake`. Assert that READY precedes the first GEN for case 1 and the child exits for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, launch a trusted executable. Record absence on trunk if new and verify the completed action on head. Save `C017-01.png`. Pass when READY precedes the first GEN on head and prior behavior remains intact.
- [ ] Lane 2. Kill during generation. Save `C017-02.png`. Pass when the request fails once.
- [ ] Lane 3. Delay READY past deadline. Save `C017-03.png`. Pass when the child exits.
- [ ] Lane 4. Close the client. Save `C017-04.png`. Pass when the pipe drains or the worker exits.
- [ ] Lane 5. In a clean home, launch a trusted executable twice. Save `C017-05.png`. Pass when READY precedes the first GEN on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, kill during generation while a second operator runs the primary case. Save `C017-06.png`. Pass when the request fails once without affecting the other result.
- [ ] Lane 7. After a process restart, delay READY past deadline. Save `C017-07.png`. Pass when the child exits with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, close the client. Save `C017-08.png`. Pass when the pipe drains or the worker exits without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C017-09.png`. Pass when READY precedes the first GEN without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, launch a trusted executable using the recorded revision. Save `C017-10.png`. Pass when READY precedes the first GEN and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to launch a trusted executable and separately to observe that READY precedes the first GEN.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C017/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 5000 ms for isolated work or 10000 ms end to end. Without parity apply only absolute limits.

**Review gate.** None. C017 is not review-gated.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that the pipe drains or the worker exits. Freeze children, revert the `C017` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c018"></a>

## Run the Inkling reference engine (C018)

**Depends on.** C017, C002. Base `main`. Owner `C018` alone writes `cata/c018-cpu`. Title `feat(cpu): run the Inkling reference engine`.

Goal. Build approved pinned C++ Inkling sources outside the oracle tree and launch the seeded two-thread CPU fixture. Exclude claiming CPU support for GPU-only families.

**Files.**

- [ ] Own only `engines/cpu/inkling.cmake`, `engines/cpu/entry.cpp`, `modules/C018.cmake`, `tests/C018.cmake` and `docs/contracts/C018.md`. Record the path diff.

**Build.**

- [ ] In `engines/cpu/inkling.cmake`, implement the primary path to generate four greedy tokens. Capture its first successful result.
- [ ] Cover the boundary where operators switch to a 32-token input. Check that the longer case matches. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C018.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Generate four greedy tokens. Confirm that IDs equal the reference. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C018.cmake`. Assert that IDs equal the reference for case 1 and the worker rejects it for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, generate four greedy tokens. Record absence on trunk if new and verify the completed action on head. Save `C018-01.png`. Pass when IDs equal the reference on head and prior behavior remains intact.
- [ ] Lane 2. Switch to a 32-token input. Save `C018-02.png`. Pass when the longer case matches.
- [ ] Lane 3. Send an invalid ID. Save `C018-03.png`. Pass when the worker rejects it.
- [ ] Lane 4. Repeat in a clean process. Save `C018-04.png`. Pass when no old context survives.
- [ ] Lane 5. In a clean home, generate four greedy tokens twice. Save `C018-05.png`. Pass when IDs equal the reference on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, switch to a 32-token input while a second operator runs the primary case. Save `C018-06.png`. Pass when the longer case matches without affecting the other result.
- [ ] Lane 7. After a process restart, send an invalid ID. Save `C018-07.png`. Pass when the worker rejects it with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, repeat in a clean process. Save `C018-08.png`. Pass when no old context survives without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C018-09.png`. Pass when IDs equal the reference without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, generate four greedy tokens using the recorded revision. Save `C018-10.png`. Pass when IDs equal the reference and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to generate four greedy tokens and separately to observe that IDs equal the reference.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C018/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 2000 ms for isolated work or 4000 ms end to end. Without parity apply only absolute limits.

**Review gate.** None. C018 is not review-gated.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that no old context survives. Freeze children, revert the `C018` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c019"></a>

## Enumerate accelerator capacity (C019)

**Depends on.** C004, C003. Base `main`. Owner `C019` alone writes `cata/c019-device`. Title `feat(device): enumerate accelerator capacity`.

Goal. Report per-device backend, architecture, free memory and availability with explicit unknown fields. Exclude choosing a quantization.

**Files.**

- [ ] Own only `src/device/inventory.cpp`, `include/cata/device.hpp`, `modules/C019.cmake`, `tests/C019.cmake` and `docs/contracts/C019.md`. Record the path diff.

**Build.**

- [ ] In `src/device/inventory.cpp`, implement the primary path to inspect a CPU-only host. Capture its first successful result.
- [ ] Cover the boundary where operators hide one GPU. Check that only visible devices appear. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C019.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Inspect a CPU-only host. Confirm that no accelerator is invented. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C019.cmake`. Assert that no accelerator is invented for case 1 and an actionable diagnostic appears for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, inspect a CPU-only host. Record absence on trunk if new and verify the completed action on head. Save `C019-01.png`. Pass when no accelerator is invented on head and prior behavior remains intact.
- [ ] Lane 2. Hide one GPU. Save `C019-02.png`. Pass when only visible devices appear.
- [ ] Lane 3. Remove the driver. Save `C019-03.png`. Pass when an actionable diagnostic appears.
- [ ] Lane 4. Query two devices. Save `C019-04.png`. Pass when their memory is not pooled.
- [ ] Lane 5. In a clean home, inspect a CPU-only host twice. Save `C019-05.png`. Pass when no accelerator is invented on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, hide one GPU while a second operator runs the primary case. Save `C019-06.png`. Pass when only visible devices appear without affecting the other result.
- [ ] Lane 7. After a process restart, remove the driver. Save `C019-07.png`. Pass when an actionable diagnostic appears with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, query two devices. Save `C019-08.png`. Pass when their memory is not pooled without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C019-09.png`. Pass when no accelerator is invented without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, inspect a CPU-only host using the recorded revision. Save `C019-10.png`. Pass when no accelerator is invented and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to inspect a CPU-only host and separately to observe that no accelerator is invented.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C019/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 3000 ms for isolated work or 6000 ms end to end. Without parity apply only absolute limits.

**Review gate.** None. C019 is not review-gated.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that their memory is not pooled. Freeze children, revert the `C019` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c020"></a>

## Run the native NVIDIA worker (C020)

**Depends on.** C017, C019, C002. Base `main`. Owner `C020` alone writes `cata/c020-cuda`. Title `build(cuda): run the native NVIDIA worker`.

Goal. Build the pinned CUDA target with NVCC, runtime and BLAS and prove a Qwen4 Compact session on NVIDIA. Exclude calling the CUDA binary FTLC output.

**Files.**

- [ ] Own only `engines/cuda/backend.cmake`, `engines/cuda/profile.json`, `modules/C020.cmake`, `tests/C020.cmake` and `docs/contracts/C020.md`. Record the path diff.

**Build.**

- [ ] In `engines/cuda/backend.cmake`, implement the primary path to start the approved Qwen4 pack. Capture its first successful result.
- [ ] Cover the boundary where operators decode a fixed prompt. Check that IDs match the same CUDA oracle. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C020.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Start the approved Qwen4 pack. Confirm that READY follows device allocation. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C020.cmake`. Assert that READY follows device allocation for case 1 and startup names the missing GPU for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, start the approved Qwen4 pack. Record absence on trunk if new and verify the completed action on head. Save `C020-01.png`. Pass when READY follows device allocation on head and prior behavior remains intact.
- [ ] Lane 2. Decode a fixed prompt. Save `C020-02.png`. Pass when IDs match the same CUDA oracle.
- [ ] Lane 3. Select an unavailable device. Save `C020-03.png`. Pass when startup names the missing GPU.
- [ ] Lane 4. Stop the worker. Save `C020-04.png`. Pass when device allocations return to baseline.
- [ ] Lane 5. In a clean home, start the approved Qwen4 pack twice. Save `C020-05.png`. Pass when READY follows device allocation on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, decode a fixed prompt while a second operator runs the primary case. Save `C020-06.png`. Pass when IDs match the same CUDA oracle without affecting the other result.
- [ ] Lane 7. After a process restart, select an unavailable device. Save `C020-07.png`. Pass when startup names the missing GPU with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, stop the worker. Save `C020-08.png`. Pass when device allocations return to baseline without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C020-09.png`. Pass when READY follows device allocation without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, start the approved Qwen4 pack using the recorded revision. Save `C020-10.png`. Pass when READY follows device allocation and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to start the approved Qwen4 pack and separately to observe that READY follows device allocation.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C020/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 180000 ms for isolated work or 360000 ms end to end. Without parity apply only absolute limits.

**Review gate.** None. C020 is not review-gated.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that device allocations return to baseline. Freeze children, revert the `C020` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c021"></a>

## Run the AMD worker (C021)

**Depends on.** C017, C019, C002. Base `main`. Owner `C021` alone writes `cata/c021-hip`. Title `build(hip): run the AMD worker`.

Goal. Use HIP and hipBLAS on a supported ROCm host and record the selected architecture. Exclude bundling unapproved ROCm libraries.

**Files.**

- [ ] Own only `engines/hip/backend.cmake`, `engines/hip/profile.json`, `modules/C021.cmake`, `tests/C021.cmake` and `docs/contracts/C021.md`. Record the path diff.

**Build.**

- [ ] In `engines/hip/backend.cmake`, implement the primary path to run the approved AMD profile. Capture its first successful result.
- [ ] Cover the boundary where operators replay greedy tokens. Check that the HIP reference agrees. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C021.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Run the approved AMD profile. Confirm that the device is identified. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C021.cmake`. Assert that the device is identified for case 1 and the host refuses launch for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, run the approved AMD profile. Record absence on trunk if new and verify the completed action on head. Save `C021-01.png`. Pass when the device is identified on head and prior behavior remains intact.
- [ ] Lane 2. Replay greedy tokens. Save `C021-02.png`. Pass when the HIP reference agrees.
- [ ] Lane 3. Select an unsupported architecture. Save `C021-03.png`. Pass when the host refuses launch.
- [ ] Lane 4. Release the session. Save `C021-04.png`. Pass when the device is reusable.
- [ ] Lane 5. In a clean home, run the approved AMD profile twice. Save `C021-05.png`. Pass when the device is identified on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, replay greedy tokens while a second operator runs the primary case. Save `C021-06.png`. Pass when the HIP reference agrees without affecting the other result.
- [ ] Lane 7. After a process restart, select an unsupported architecture. Save `C021-07.png`. Pass when the host refuses launch with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, release the session. Save `C021-08.png`. Pass when the device is reusable without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C021-09.png`. Pass when the device is identified without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, run the approved AMD profile using the recorded revision. Save `C021-10.png`. Pass when the device is identified and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to run the approved AMD profile and separately to observe that the device is identified.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C021/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 180000 ms for isolated work or 360000 ms end to end. Without parity apply only absolute limits.

**Review gate.** None. C021 is not review-gated.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that the device is reusable. Freeze children, revert the `C021` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c022"></a>

## Run the Intel worker (C022)

**Depends on.** C017, C019, C002. Base `main`. Owner `C022` alone writes `cata/c022-sycl`. Title `build(sycl): run the Intel worker`.

Goal. Select the pinned oneAPI build and record the oneMKL or native path on Intel Arc. Exclude assuming CUDA feature coverage.

**Files.**

- [ ] Own only `engines/sycl/backend.cmake`, `engines/sycl/profile.json`, `modules/C022.cmake`, `tests/C022.cmake` and `docs/contracts/C022.md`. Record the path diff.

**Build.**

- [ ] In `engines/sycl/backend.cmake`, implement the primary path to run an approved Intel profile. Capture its first successful result.
- [ ] Cover the boundary where operators decode a fixed prompt. Check that the SYCL oracle agrees. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C022.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Run an approved Intel profile. Confirm that the Arc device appears. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C022.cmake`. Assert that the Arc device appears for case 1 and launch reports the missing dependency for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, run an approved Intel profile. Record absence on trunk if new and verify the completed action on head. Save `C022-01.png`. Pass when the Arc device appears on head and prior behavior remains intact.
- [ ] Lane 2. Decode a fixed prompt. Save `C022-02.png`. Pass when the SYCL oracle agrees.
- [ ] Lane 3. Remove required libraries. Save `C022-03.png`. Pass when launch reports the missing dependency.
- [ ] Lane 4. Request an unsupported family. Save `C022-04.png`. Pass when no CPU substitution occurs.
- [ ] Lane 5. In a clean home, run an approved Intel profile twice. Save `C022-05.png`. Pass when the Arc device appears on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, decode a fixed prompt while a second operator runs the primary case. Save `C022-06.png`. Pass when the SYCL oracle agrees without affecting the other result.
- [ ] Lane 7. After a process restart, remove required libraries. Save `C022-07.png`. Pass when launch reports the missing dependency with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, request an unsupported family. Save `C022-08.png`. Pass when no CPU substitution occurs without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C022-09.png`. Pass when the Arc device appears without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, run an approved Intel profile using the recorded revision. Save `C022-10.png`. Pass when the Arc device appears and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to run an approved Intel profile and separately to observe that the Arc device appears.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C022/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 180000 ms for isolated work or 360000 ms end to end. Without parity apply only absolute limits.

**Review gate.** None. C022 is not review-gated.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that no CPU substitution occurs. Freeze children, revert the `C022` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c023"></a>

## Run the Apple worker (C023)

**Depends on.** C017, C019, C002. Base `main`. Owner `C023` alone writes `cata/c023-metal`. Title `build(metal): run the Apple worker`.

Goal. Use Apple Clang and Metal frameworks with unified memory accounting on supported hardware. Exclude treating shared memory as additional VRAM.

**Files.**

- [ ] Own only `engines/metal/backend.cmake`, `engines/metal/profile.json`, `modules/C023.cmake`, `tests/C023.cmake` and `docs/contracts/C023.md`. Record the path diff.

**Build.**

- [ ] In `engines/metal/backend.cmake`, implement the primary path to start a compatible pack. Capture its first successful result.
- [ ] Cover the boundary where operators decode one prompt. Check that the Metal oracle agrees. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C023.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Start a compatible pack. Confirm that Metal reports ready. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C023.cmake`. Assert that Metal reports ready for case 1 and admission fails for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, start a compatible pack. Record absence on trunk if new and verify the completed action on head. Save `C023-01.png`. Pass when Metal reports ready on head and prior behavior remains intact.
- [ ] Lane 2. Decode one prompt. Save `C023-02.png`. Pass when the Metal oracle agrees.
- [ ] Lane 3. Exceed the unified memory budget. Save `C023-03.png`. Pass when admission fails.
- [ ] Lane 4. Close the worker. Save `C023-04.png`. Pass when the next launch succeeds.
- [ ] Lane 5. In a clean home, start a compatible pack twice. Save `C023-05.png`. Pass when Metal reports ready on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, decode one prompt while a second operator runs the primary case. Save `C023-06.png`. Pass when the Metal oracle agrees without affecting the other result.
- [ ] Lane 7. After a process restart, exceed the unified memory budget. Save `C023-07.png`. Pass when admission fails with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, close the worker. Save `C023-08.png`. Pass when the next launch succeeds without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C023-09.png`. Pass when Metal reports ready without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, start a compatible pack using the recorded revision. Save `C023-10.png`. Pass when Metal reports ready and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to start a compatible pack and separately to observe that Metal reports ready.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C023/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 180000 ms for isolated work or 360000 ms end to end. Without parity apply only absolute limits.

**Review gate.** None. C023 is not review-gated.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that the next launch succeeds. Freeze children, revert the `C023` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c024"></a>

## Resolve shape-specific launch contracts (C024)

**Depends on.** C018, C020, C013, C015. Base `main`. Owner `C024` alone writes `cata/c024-packs`. Title `feat(engine): resolve shape-specific launch contracts`.

Goal. Translate validated pack roles into exact worker argv, dialect and tokenizer for every pinned model shape. Exclude silent substitution of nearby quantizations.

**Files.**

- [ ] Own only `engines/registry.json`, `src/worker/launch.cpp`, `modules/C024.cmake`, `tests/C024.cmake` and `docs/contracts/C024.md`. Record the path diff.

**Build.**

- [ ] In `engines/registry.json`, implement the primary path to launch a split pack. Capture its first successful result.
- [ ] Cover the boundary where operators omit a required draft asset. Check that planning identifies its role. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C024.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Launch a split pack. Confirm that each shard binds in order. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C024.cmake`. Assert that each shard binds in order for case 1 and no expert arguments leak in for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, launch a split pack. Record absence on trunk if new and verify the completed action on head. Save `C024-01.png`. Pass when each shard binds in order on head and prior behavior remains intact.
- [ ] Lane 2. Omit a required draft asset. Save `C024-02.png`. Pass when planning identifies its role.
- [ ] Lane 3. Choose a dense-only variant. Save `C024-03.png`. Pass when no expert arguments leak in.
- [ ] Lane 4. Switch families. Save `C024-04.png`. Pass when the new dialect handles the first request.
- [ ] Lane 5. In a clean home, launch a split pack twice. Save `C024-05.png`. Pass when each shard binds in order on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, omit a required draft asset while a second operator runs the primary case. Save `C024-06.png`. Pass when planning identifies its role without affecting the other result.
- [ ] Lane 7. After a process restart, choose a dense-only variant. Save `C024-07.png`. Pass when no expert arguments leak in with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, switch families. Save `C024-08.png`. Pass when the new dialect handles the first request without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C024-09.png`. Pass when each shard binds in order without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, launch a split pack using the recorded revision. Save `C024-10.png`. Pass when each shard binds in order and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to launch a split pack and separately to observe that each shard binds in order.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C024/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 3000 ms for isolated work or 6000 ms end to end. Without parity apply only absolute limits.

**Review gate.** None. C024 is not review-gated.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that the new dialect handles the first request. Freeze children, revert the `C024` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c025"></a>

## Map sampling and stopping policies (C025)

**Depends on.** C018, C012. Base `main`. Owner `C025` alone writes `cata/c025-sample`. Title `feat(runtime): map sampling and stopping policies`.

Goal. Translate seeds, temperature, penalties, stop strings and reasoning limits into supported worker controls. Exclude changing scheduler policy.

**Files.**

- [ ] Own only `src/runtime/sampling.cpp`, `include/cata/sampling.hpp`, `modules/C025.cmake`, `tests/C025.cmake` and `docs/contracts/C025.md`. Record the path diff.

**Build.**

- [ ] In `src/runtime/sampling.cpp`, implement the primary path to decode greedily. Capture its first successful result.
- [ ] Cover the boundary where operators set a fixed seed. Check that the same backend reproduces the reference. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C025.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Decode greedily. Confirm that all IDs match. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C025.cmake`. Assert that all IDs match for case 1 and the suffix stays hidden for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, decode greedily. Record absence on trunk if new and verify the completed action on head. Save `C025-01.png`. Pass when all IDs match on head and prior behavior remains intact.
- [ ] Lane 2. Set a fixed seed. Save `C025-02.png`. Pass when the same backend reproduces the reference.
- [ ] Lane 3. Split a stop string across tokens. Save `C025-03.png`. Pass when the suffix stays hidden.
- [ ] Lane 4. Exceed context. Save `C025-04.png`. Pass when the request fails before decode.
- [ ] Lane 5. In a clean home, decode greedily twice. Save `C025-05.png`. Pass when all IDs match on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, set a fixed seed while a second operator runs the primary case. Save `C025-06.png`. Pass when the same backend reproduces the reference without affecting the other result.
- [ ] Lane 7. After a process restart, split a stop string across tokens. Save `C025-07.png`. Pass when the suffix stays hidden with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, exceed context. Save `C025-08.png`. Pass when the request fails before decode without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C025-09.png`. Pass when all IDs match without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, decode greedily using the recorded revision. Save `C025-10.png`. Pass when all IDs match and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to decode greedily and separately to observe that all IDs match.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C025/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 2000 ms for isolated work or 4000 ms end to end. Without parity apply only absolute limits.

**Review gate.** None. C025 is not review-gated.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that the request fails before decode. Freeze children, revert the `C025` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c026"></a>

## Scope prefix reuse by session (C026)

**Depends on.** C017, C018. Base `main`. Owner `C026` alone writes `cata/c026-kv`. Title `feat(cache): scope prefix reuse by session`.

Goal. Key reusable state by model, adapter, session, context and token prefix and invalidate on epoch change. Exclude cross-user cache sharing.

**Files.**

- [ ] Own only `src/runtime/cache.cpp`, `include/cata/cache.hpp`, `modules/C026.cmake`, `tests/C026.cmake` and `docs/contracts/C026.md`. Record the path diff.

**Build.**

- [ ] In `src/runtime/cache.cpp`, implement the primary path to continue a conversation. Capture its first successful result.
- [ ] Cover the boundary where operators change a middle token. Check that reuse stops at the common prefix. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C026.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Continue a conversation. Confirm that cold and warm answers agree. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C026.cmake`. Assert that cold and warm answers agree for case 1 and old state is inaccessible for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, continue a conversation. Record absence on trunk if new and verify the completed action on head. Save `C026-01.png`. Pass when cold and warm answers agree on head and prior behavior remains intact.
- [ ] Lane 2. Change a middle token. Save `C026-02.png`. Pass when reuse stops at the common prefix.
- [ ] Lane 3. Rotate the model. Save `C026-03.png`. Pass when old state is inaccessible.
- [ ] Lane 4. Exhaust capacity. Save `C026-04.png`. Pass when eviction preserves active work.
- [ ] Lane 5. In a clean home, continue a conversation twice. Save `C026-05.png`. Pass when cold and warm answers agree on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, change a middle token while a second operator runs the primary case. Save `C026-06.png`. Pass when reuse stops at the common prefix without affecting the other result.
- [ ] Lane 7. After a process restart, rotate the model. Save `C026-07.png`. Pass when old state is inaccessible with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, exhaust capacity. Save `C026-08.png`. Pass when eviction preserves active work without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C026-09.png`. Pass when cold and warm answers agree without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, continue a conversation using the recorded revision. Save `C026-10.png`. Pass when cold and warm answers agree and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to continue a conversation and separately to observe that cold and warm answers agree.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C026/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 3000 ms for isolated work or 6000 ms end to end. Without parity apply only absolute limits.

**Review gate.** None. C026 is not review-gated.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that eviction preserves active work. Freeze children, revert the `C026` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c027"></a>

## Cancel only the owning generation (C027)

**Depends on.** C026, C025. Base `main`. Owner `C027` alone writes `cata/c027-cancel`. Title `feat(runtime): cancel only the owning generation`.

Goal. Bind cancellation to worker epoch, slot and generation and drain through a terminal event before reuse. Exclude automatic request replay.

**Files.**

- [ ] Own only `src/runtime/cancel.cpp`, `src/worker/host.cpp`, `modules/C027.cmake`, `tests/C027.cmake` and `docs/contracts/C027.md`. Record the path diff.

**Build.**

- [ ] In `src/runtime/cancel.cpp`, implement the primary path to cancel during prefill. Capture its first successful result.
- [ ] Cover the boundary where operators cancel twice. Check that there is one terminal outcome. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C027.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Cancel during prefill. Confirm that no later token reaches the client. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C027.cmake`. Assert that no later token reaches the client for case 1 and the new job finishes for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, cancel during prefill. Record absence on trunk if new and verify the completed action on head. Save `C027-01.png`. Pass when no later token reaches the client on head and prior behavior remains intact.
- [ ] Lane 2. Cancel twice. Save `C027-02.png`. Pass when there is one terminal outcome.
- [ ] Lane 3. Deliver a stale cancel. Save `C027-03.png`. Pass when the new job finishes.
- [ ] Lane 4. Kill while draining. Save `C027-04.png`. Pass when a new epoch starts cleanly.
- [ ] Lane 5. In a clean home, cancel during prefill twice. Save `C027-05.png`. Pass when no later token reaches the client on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, cancel twice while a second operator runs the primary case. Save `C027-06.png`. Pass when there is one terminal outcome without affecting the other result.
- [ ] Lane 7. After a process restart, deliver a stale cancel. Save `C027-07.png`. Pass when the new job finishes with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, kill while draining. Save `C027-08.png`. Pass when a new epoch starts cleanly without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C027-09.png`. Pass when no later token reaches the client without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, cancel during prefill using the recorded revision. Save `C027-10.png`. Pass when no later token reaches the client and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to cancel during prefill and separately to observe that no later token reaches the client.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C027/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 3000 ms for isolated work or 6000 ms end to end. Without parity apply only absolute limits.

**Review gate.** None. C027 is not review-gated.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that a new epoch starts cleanly. Freeze children, revert the `C027` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c028"></a>

## Bound the admission queue (C028)

**Depends on.** C027. Base `main`. Owner `C028` alone writes `cata/c028-queue`. Title `feat(runtime): bound the admission queue`.

Goal. Reserve slots and context bytes before dispatch with deadlines and a bounded fair queue. Exclude continuous batch fusion.

**Files.**

- [ ] Own only `src/runtime/queue.cpp`, `include/cata/queue.hpp`, `modules/C028.cmake`, `tests/C028.cmake` and `docs/contracts/C028.md`. Record the path diff.

**Build.**

- [ ] In `src/runtime/queue.cpp`, implement the primary path to submit two jobs to one slot. Capture its first successful result.
- [ ] Cover the boundary where operators expire a queued request. Check that no GEN is sent for it. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C028.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Submit two jobs to one slot. Confirm that the second waits. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C028.cmake`. Assert that the second waits for case 1 and overload is reported for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, submit two jobs to one slot. Record absence on trunk if new and verify the completed action on head. Save `C028-01.png`. Pass when the second waits on head and prior behavior remains intact.
- [ ] Lane 2. Expire a queued request. Save `C028-02.png`. Pass when no GEN is sent for it.
- [ ] Lane 3. Fill the queue. Save `C028-03.png`. Pass when overload is reported.
- [ ] Lane 4. Release a large job. Save `C028-04.png`. Pass when all reservations return.
- [ ] Lane 5. In a clean home, submit two jobs to one slot twice. Save `C028-05.png`. Pass when the second waits on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, expire a queued request while a second operator runs the primary case. Save `C028-06.png`. Pass when no GEN is sent for it without affecting the other result.
- [ ] Lane 7. After a process restart, fill the queue. Save `C028-07.png`. Pass when overload is reported with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, release a large job. Save `C028-08.png`. Pass when all reservations return without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C028-09.png`. Pass when the second waits without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, submit two jobs to one slot using the recorded revision. Save `C028-10.png`. Pass when the second waits and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to submit two jobs to one slot and separately to observe that the second waits.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C028/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 3000 ms for isolated work or 6000 ms end to end. Without parity apply only absolute limits.

**Review gate.** None. C028 is not review-gated.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that all reservations return. Freeze children, revert the `C028` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c029"></a>

## Refill continuous batches by slot (C029)

**Depends on.** C028, C020. Base `main`. Owner `C029` alone writes `cata/c029-batch`. Title `feat(runtime): refill continuous batches by slot`.

Goal. Track slot events and refill on completion only for engines advertising batch capability. Exclude changing sampling semantics.

**Files.**

- [ ] Own only `src/runtime/batch.cpp`, `src/worker/batch_frames.cpp`, `modules/C029.cmake`, `tests/C029.cmake` and `docs/contracts/C029.md`. Record the path diff.

**Build.**

- [ ] In `src/runtime/batch.cpp`, implement the primary path to mix short and long requests. Capture its first successful result.
- [ ] Cover the boundary where operators cancel one slot. Check that siblings finish. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C029.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Mix short and long requests. Confirm that each stream matches solo output. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C029.cmake`. Assert that each stream matches solo output for case 1 and the first free slot takes it for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, mix short and long requests. Record absence on trunk if new and verify the completed action on head. Save `C029-01.png`. Pass when each stream matches solo output on head and prior behavior remains intact.
- [ ] Lane 2. Cancel one slot. Save `C029-02.png`. Pass when siblings finish.
- [ ] Lane 3. Queue a third prompt. Save `C029-03.png`. Pass when the first free slot takes it.
- [ ] Lane 4. Use a serial worker. Save `C029-04.png`. Pass when no batch frames are sent.
- [ ] Lane 5. In a clean home, mix short and long requests twice. Save `C029-05.png`. Pass when each stream matches solo output on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, cancel one slot while a second operator runs the primary case. Save `C029-06.png`. Pass when siblings finish without affecting the other result.
- [ ] Lane 7. After a process restart, queue a third prompt. Save `C029-07.png`. Pass when the first free slot takes it with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, use a serial worker. Save `C029-08.png`. Pass when no batch frames are sent without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C029-09.png`. Pass when each stream matches solo output without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, mix short and long requests using the recorded revision. Save `C029-10.png`. Pass when each stream matches solo output and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to mix short and long requests and separately to observe that each stream matches solo output.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C029/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 15000 ms for isolated work or 30000 ms end to end. Without parity apply only absolute limits.

**Review gate.** None. C029 is not review-gated.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that no batch frames are sent. Freeze children, revert the `C029` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c030"></a>

## Preserve speculative decoding modes (C030)

**Depends on.** C024, C029. Base `main`. Owner `C030` alone writes `cata/c030-draft`. Title `feat(runtime): preserve speculative decoding modes`.

Goal. Validate MTP, DFlash and family-specific draft settings against accepted tokens and cache epochs. Exclude enabling unsupported draft formats.

**Files.**

- [ ] Own only `src/runtime/speculation.cpp`, `engines/drafts.json`, `modules/C030.cmake`, `tests/C030.cmake` and `docs/contracts/C030.md`. Record the path diff.

**Build.**

- [ ] In `src/runtime/speculation.cpp`, implement the primary path to disable drafting. Capture its first successful result.
- [ ] Cover the boundary where operators provide matching draft weights. Check that verified tokens equal greedy output. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C030.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Disable drafting. Confirm that the baseline path runs. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C030.cmake`. Assert that the baseline path runs for case 1 and the draft is refused for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, disable drafting. Record absence on trunk if new and verify the completed action on head. Save `C030-01.png`. Pass when the baseline path runs on head and prior behavior remains intact.
- [ ] Lane 2. Provide matching draft weights. Save `C030-02.png`. Pass when verified tokens equal greedy output.
- [ ] Lane 3. Change tokenizer identity. Save `C030-03.png`. Pass when the draft is refused.
- [ ] Lane 4. Reject a proposed suffix. Save `C030-04.png`. Pass when only accepted tokens enter cache.
- [ ] Lane 5. In a clean home, disable drafting twice. Save `C030-05.png`. Pass when the baseline path runs on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, provide matching draft weights while a second operator runs the primary case. Save `C030-06.png`. Pass when verified tokens equal greedy output without affecting the other result.
- [ ] Lane 7. After a process restart, change tokenizer identity. Save `C030-07.png`. Pass when the draft is refused with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, reject a proposed suffix. Save `C030-08.png`. Pass when only accepted tokens enter cache without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C030-09.png`. Pass when the baseline path runs without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, disable drafting using the recorded revision. Save `C030-10.png`. Pass when the baseline path runs and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to disable drafting and separately to observe that the baseline path runs.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C030/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 15000 ms for isolated work or 30000 ms end to end. Without parity apply only absolute limits.

**Review gate.** None. C030 is not review-gated.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that only accepted tokens enter cache. Freeze children, revert the `C030` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c031"></a>

## Index pinned model variants (C031)

**Depends on.** C014, C003. Base `main`. Owner `C031` alone writes `cata/c031-catalog`. Title `feat(models): index pinned model variants`.

Goal. Track provider, build, quantization, revision, role, size, digest and consent conditions separately. Exclude downloading files.

**Files.**

- [ ] Own only `src/models/catalog.cpp`, `resources/catalog.json`, `modules/C031.cmake`, `tests/C031.cmake` and `docs/contracts/C031.md`. Record the path diff.

**Build.**

- [ ] In `src/models/catalog.cpp`, implement the primary path to choose an explicit provider. Capture its first successful result.
- [ ] Cover the boundary where operators inspect a gated pack. Check that consent is required. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C031.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Choose an explicit provider. Confirm that selection survives reload. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C031.cmake`. Assert that selection survives reload for case 1 and unverified status appears for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, choose an explicit provider. Record absence on trunk if new and verify the completed action on head. Save `C031-01.png`. Pass when selection survives reload on head and prior behavior remains intact.
- [ ] Lane 2. Inspect a gated pack. Save `C031-02.png`. Pass when consent is required.
- [ ] Lane 3. Remove a digest. Save `C031-03.png`. Pass when unverified status appears.
- [ ] Lane 4. List variants. Save `C031-04.png`. Pass when family limits match the reference.
- [ ] Lane 5. In a clean home, choose an explicit provider twice. Save `C031-05.png`. Pass when selection survives reload on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, inspect a gated pack while a second operator runs the primary case. Save `C031-06.png`. Pass when consent is required without affecting the other result.
- [ ] Lane 7. After a process restart, remove a digest. Save `C031-07.png`. Pass when unverified status appears with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, list variants. Save `C031-08.png`. Pass when family limits match the reference without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C031-09.png`. Pass when selection survives reload without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, choose an explicit provider using the recorded revision. Save `C031-10.png`. Pass when selection survives reload and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to choose an explicit provider and separately to observe that selection survives reload.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C031/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 500 ms for isolated work or 1000 ms end to end. Without parity apply only absolute limits.

**Review gate.** None. C031 is not review-gated.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that family limits match the reference. Freeze children, revert the `C031` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c032"></a>

## Stage model transfers privately (C032)

**Depends on.** C031. Base `main`. Owner `C032` alone writes `cata/c032-fetch`. Title `feat(download): stage model transfers privately`.

Goal. Stream trusted HTTPS sources into per-job partial files with bounded buffers and disk preflight. Exclude publishing partial files.

**Files.**

- [ ] Own only `src/download/transfer.cpp`, `include/cata/transfer.hpp`, `modules/C032.cmake`, `tests/C032.cmake` and `docs/contracts/C032.md`. Record the path diff.

**Build.**

- [ ] In `src/download/transfer.cpp`, implement the primary path to fetch a 16 MiB fixture. Capture its first successful result.
- [ ] Cover the boundary where operators deny disk space. Check that no transfer starts. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C032.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Fetch a 16 MiB fixture. Confirm that all bytes reach staging. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C032.cmake`. Assert that all bytes reach staging for case 1 and credentials stay private for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, fetch a 16 MiB fixture. Record absence on trunk if new and verify the completed action on head. Save `C032-01.png`. Pass when all bytes reach staging on head and prior behavior remains intact.
- [ ] Lane 2. Deny disk space. Save `C032-02.png`. Pass when no transfer starts.
- [ ] Lane 3. Redirect across origins. Save `C032-03.png`. Pass when credentials stay private.
- [ ] Lane 4. Interrupt the connection. Save `C032-04.png`. Pass when the final name remains absent.
- [ ] Lane 5. In a clean home, fetch a 16 MiB fixture twice. Save `C032-05.png`. Pass when all bytes reach staging on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, deny disk space while a second operator runs the primary case. Save `C032-06.png`. Pass when no transfer starts without affecting the other result.
- [ ] Lane 7. After a process restart, redirect across origins. Save `C032-07.png`. Pass when credentials stay private with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, interrupt the connection. Save `C032-08.png`. Pass when the final name remains absent without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C032-09.png`. Pass when all bytes reach staging without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, fetch a 16 MiB fixture using the recorded revision. Save `C032-10.png`. Pass when all bytes reach staging and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to fetch a 16 MiB fixture and separately to observe that all bytes reach staging.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C032/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 8000 ms for isolated work or 16000 ms end to end. Without parity apply only absolute limits.

**Review gate.** None. C032 is not review-gated.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that the final name remains absent. Freeze children, revert the `C032` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c033"></a>

## Persist pause and resume state (C033)

**Depends on.** C032. Base `main`. Owner `C033` alone writes `cata/c033-resume`. Title `feat(download): persist pause and resume state`.

Goal. Persist validator, offset and job transitions with atomic snapshots and per-destination ownership. Exclude trusting byte counts as integrity.

**Files.**

- [ ] Own only `src/download/journal.cpp`, `src/download/ranges.cpp`, `modules/C033.cmake`, `tests/C033.cmake` and `docs/contracts/C033.md`. Record the path diff.

**Build.**

- [ ] In `src/download/journal.cpp`, implement the primary path to pause halfway. Capture its first successful result.
- [ ] Cover the boundary where operators restart with a stable ETag. Check that only the missing range transfers. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C033.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Pause halfway. Confirm that the journal records the committed offset. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C033.cmake`. Assert that the journal records the committed offset for case 1 and old bytes are not appended for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, pause halfway. Record absence on trunk if new and verify the completed action on head. Save `C033-01.png`. Pass when the journal records the committed offset on head and prior behavior remains intact.
- [ ] Lane 2. Restart with a stable ETag. Save `C033-02.png`. Pass when only the missing range transfers.
- [ ] Lane 3. Change ETag. Save `C033-03.png`. Pass when old bytes are not appended.
- [ ] Lane 4. Return HTTP 200 on resume. Save `C033-04.png`. Pass when the file restarts cleanly.
- [ ] Lane 5. In a clean home, pause halfway twice. Save `C033-05.png`. Pass when the journal records the committed offset on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, restart with a stable ETag while a second operator runs the primary case. Save `C033-06.png`. Pass when only the missing range transfers without affecting the other result.
- [ ] Lane 7. After a process restart, change ETag. Save `C033-07.png`. Pass when old bytes are not appended with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, return HTTP 200 on resume. Save `C033-08.png`. Pass when the file restarts cleanly without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C033-09.png`. Pass when the journal records the committed offset without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, pause halfway using the recorded revision. Save `C033-10.png`. Pass when the journal records the committed offset and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to pause halfway and separately to observe that the journal records the committed offset.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C033/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 8000 ms for isolated work or 16000 ms end to end. Without parity apply only absolute limits.

**Review gate.** None. C033 is not review-gated.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that the file restarts cleanly. Freeze children, revert the `C033` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c034"></a>

## Admit only verified artifacts (C034)

**Depends on.** C033, C009. Base `main`. Owner `C034` alone writes `cata/c034-verify`. Title `feat(download): admit only verified artifacts`.

Goal. Use established digest libraries, size checks and shard inspection before atomic promotion. Exclude mutating user-owned originals.

**Files.**

- [ ] Own only `src/download/verify.cpp`, `src/models/publish.cpp`, `modules/C034.cmake`, `tests/C034.cmake` and `docs/contracts/C034.md`. Record the path diff.

**Build.**

- [ ] In `src/download/verify.cpp`, implement the primary path to verify a complete set. Capture its first successful result.
- [ ] Cover the boundary where operators flip a byte. Check that no final file appears. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C034.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Verify a complete set. Confirm that the catalog sees one installation. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C034.cmake`. Assert that the catalog sees one installation for case 1 and one valid version wins for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, verify a complete set. Record absence on trunk if new and verify the completed action on head. Save `C034-01.png`. Pass when the catalog sees one installation on head and prior behavior remains intact.
- [ ] Lane 2. Flip a byte. Save `C034-02.png`. Pass when no final file appears.
- [ ] Lane 3. Race two publishers. Save `C034-03.png`. Pass when one valid version wins.
- [ ] Lane 4. Crash before rename. Save `C034-04.png`. Pass when the old installation remains usable.
- [ ] Lane 5. In a clean home, verify a complete set twice. Save `C034-05.png`. Pass when the catalog sees one installation on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, flip a byte while a second operator runs the primary case. Save `C034-06.png`. Pass when no final file appears without affecting the other result.
- [ ] Lane 7. After a process restart, race two publishers. Save `C034-07.png`. Pass when one valid version wins with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, crash before rename. Save `C034-08.png`. Pass when the old installation remains usable without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C034-09.png`. Pass when the catalog sees one installation without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, verify a complete set using the recorded revision. Save `C034-10.png`. Pass when the catalog sees one installation and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to verify a complete set and separately to observe that the catalog sees one installation.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C034/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 5000 ms for isolated work or 10000 ms end to end. Without parity apply only absolute limits.

**Review gate.** None. C034 is not review-gated.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that the old installation remains usable. Freeze children, revert the `C034` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c035"></a>

## Stage local pack imports (C035)

**Depends on.** C015, C031. Base `main`. Owner `C035` alone writes `cata/c035-import`. Title `feat(models): stage local pack imports`.

Goal. Plan required shards, auxiliaries, expert tables and prepared outputs outside the selected source. Exclude moving user files.

**Files.**

- [ ] Own only `src/models/import.cpp`, `src/models/prepare.cpp`, `modules/C035.cmake`, `tests/C035.cmake` and `docs/contracts/C035.md`. Record the path diff.

**Build.**

- [ ] In `src/models/import.cpp`, implement the primary path to import a renamed GGUF. Capture its first successful result.
- [ ] Cover the boundary where operators omit the middle shard. Check that the plan names the gap. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C035.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Import a renamed GGUF. Confirm that the plan uses its actual path. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C035.cmake`. Assert that the plan uses its actual path for case 1 and it stays auxiliary for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, import a renamed GGUF. Record absence on trunk if new and verify the completed action on head. Save `C035-01.png`. Pass when the plan uses its actual path on head and prior behavior remains intact.
- [ ] Lane 2. Omit the middle shard. Save `C035-02.png`. Pass when the plan names the gap.
- [ ] Lane 3. Include a projector. Save `C035-03.png`. Pass when it stays auxiliary.
- [ ] Lane 4. Repeat preparation. Save `C035-04.png`. Pass when the source digest is unchanged.
- [ ] Lane 5. In a clean home, import a renamed GGUF twice. Save `C035-05.png`. Pass when the plan uses its actual path on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, omit the middle shard while a second operator runs the primary case. Save `C035-06.png`. Pass when the plan names the gap without affecting the other result.
- [ ] Lane 7. After a process restart, include a projector. Save `C035-07.png`. Pass when it stays auxiliary with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, repeat preparation. Save `C035-08.png`. Pass when the source digest is unchanged without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C035-09.png`. Pass when the plan uses its actual path without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, import a renamed GGUF using the recorded revision. Save `C035-10.png`. Pass when the plan uses its actual path and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to import a renamed GGUF and separately to observe that the plan uses its actual path.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C035/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 8000 ms for isolated work or 16000 ms end to end. Without parity apply only absolute limits.

**Review gate.** None. C035 is not review-gated.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that the source digest is unchanged. Freeze children, revert the `C035` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c036"></a>

## Budget model placement (C036)

**Depends on.** C019, C031, C015. Base `main`. Owner `C036` alone writes `cata/c036-fit`. Title `feat(planner): budget model placement`.

Goal. Account for disk, host RAM, VRAM, context, KV type, expert cache, prefill and device headroom before launch. Exclude assuming free memory is constant.

**Files.**

- [ ] Own only `src/planner/fit.cpp`, `include/cata/fit.hpp`, `modules/C036.cmake`, `tests/C036.cmake` and `docs/contracts/C036.md`. Record the path diff.

**Build.**

- [ ] In `src/planner/fit.cpp`, implement the primary path to fit an exact boundary. Capture its first successful result.
- [ ] Cover the boundary where operators reduce VRAM by one block. Check that placement changes or fails. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C036.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Fit an exact boundary. Confirm that the chosen profile agrees. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C036.cmake`. Assert that the chosen profile agrees for case 1 and KV cost increases for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, fit an exact boundary. Record absence on trunk if new and verify the completed action on head. Save `C036-01.png`. Pass when the chosen profile agrees on head and prior behavior remains intact.
- [ ] Lane 2. Reduce VRAM by one block. Save `C036-02.png`. Pass when placement changes or fails.
- [ ] Lane 3. Increase context. Save `C036-03.png`. Pass when KV cost increases.
- [ ] Lane 4. Hide telemetry. Save `C036-04.png`. Pass when the plan reports unknown capacity.
- [ ] Lane 5. In a clean home, fit an exact boundary twice. Save `C036-05.png`. Pass when the chosen profile agrees on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, reduce VRAM by one block while a second operator runs the primary case. Save `C036-06.png`. Pass when placement changes or fails without affecting the other result.
- [ ] Lane 7. After a process restart, increase context. Save `C036-07.png`. Pass when KV cost increases with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, hide telemetry. Save `C036-08.png`. Pass when the plan reports unknown capacity without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C036-09.png`. Pass when the chosen profile agrees without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, fit an exact boundary using the recorded revision. Save `C036-10.png`. Pass when the chosen profile agrees and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to fit an exact boundary and separately to observe that the chosen profile agrees.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C036/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 2000 ms for isolated work or 4000 ms end to end. Without parity apply only absolute limits.

**Review gate.** None. C036 is not review-gated.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that the plan reports unknown capacity. Freeze children, revert the `C036` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c037"></a>

## Activate versioned installations (C037)

**Depends on.** C034, C035, C036, C024. Base `main`. Owner `C037` alone writes `cata/c037-install`. Title `feat(models): activate versioned installations`.

Goal. Switch validated installations atomically and protect files leased by running workers. Exclude deleting external models.

**Files.**

- [ ] Own only `src/models/lifecycle.cpp`, `src/models/leases.cpp`, `modules/C037.cmake`, `tests/C037.cmake` and `docs/contracts/C037.md`. Record the path diff.

**Build.**

- [ ] In `src/models/lifecycle.cpp`, implement the primary path to activate a valid install. Capture its first successful result.
- [ ] Cover the boundary where operators interrupt upgrade. Check that the prior revision launches. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C037.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Activate a valid install. Confirm that the next launch reads its revision. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C037.cmake`. Assert that the next launch reads its revision for case 1 and removal is blocked for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, activate a valid install. Record absence on trunk if new and verify the completed action on head. Save `C037-01.png`. Pass when the next launch reads its revision on head and prior behavior remains intact.
- [ ] Lane 2. Interrupt upgrade. Save `C037-02.png`. Pass when the prior revision launches.
- [ ] Lane 3. Remove a leased install. Save `C037-03.png`. Pass when removal is blocked.
- [ ] Lane 4. Unregister a linked pack. Save `C037-04.png`. Pass when user bytes remain.
- [ ] Lane 5. In a clean home, activate a valid install twice. Save `C037-05.png`. Pass when the next launch reads its revision on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, interrupt upgrade while a second operator runs the primary case. Save `C037-06.png`. Pass when the prior revision launches without affecting the other result.
- [ ] Lane 7. After a process restart, remove a leased install. Save `C037-07.png`. Pass when removal is blocked with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, unregister a linked pack. Save `C037-08.png`. Pass when user bytes remain without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C037-09.png`. Pass when the next launch reads its revision without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, activate a valid install using the recorded revision. Save `C037-10.png`. Pass when the next launch reads its revision and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to activate a valid install and separately to observe that the next launch reads its revision.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C037/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 8000 ms for isolated work or 16000 ms end to end. Without parity apply only absolute limits.

**Review gate.** None. C037 is not review-gated.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that user bytes remain. Freeze children, revert the `C037` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c038"></a>

## Serve bounded local requests (C038)

**Depends on.** C017. Base `main`. Owner `C038` alone writes `cata/c038-http`. Title `feat(http): serve bounded local requests`.

Goal. Bind loopback, cap headers and bodies, enforce deadlines and expose health and model discovery. Exclude public network binding.

**Files.**

- [ ] Own only `src/http/listener.cpp`, `src/http/routes.cpp`, `modules/C038.cmake`, `tests/C038.cmake` and `docs/contracts/C038.md`. Record the path diff.

**Build.**

- [ ] In `src/http/listener.cpp`, implement the primary path to query /health after READY. Capture its first successful result.
- [ ] Cover the boundary where operators query /v1/models. Check that the served identity appears. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C038.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Query /health after READY. Confirm that readiness is true. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C038.cmake`. Assert that readiness is true for case 1 and the connection closes safely for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, query /health after READY. Record absence on trunk if new and verify the completed action on head. Save `C038-01.png`. Pass when readiness is true on head and prior behavior remains intact.
- [ ] Lane 2. Query /v1/models. Save `C038-02.png`. Pass when the served identity appears.
- [ ] Lane 3. Send conflicting lengths. Save `C038-03.png`. Pass when the connection closes safely.
- [ ] Lane 4. Disconnect mid-body. Save `C038-04.png`. Pass when no worker starts.
- [ ] Lane 5. In a clean home, query /health after READY twice. Save `C038-05.png`. Pass when readiness is true on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, query /v1/models while a second operator runs the primary case. Save `C038-06.png`. Pass when the served identity appears without affecting the other result.
- [ ] Lane 7. After a process restart, send conflicting lengths. Save `C038-07.png`. Pass when the connection closes safely with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, disconnect mid-body. Save `C038-08.png`. Pass when no worker starts without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C038-09.png`. Pass when readiness is true without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, query /health after READY using the recorded revision. Save `C038-10.png`. Pass when readiness is true and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to query /health after READY and separately to observe that readiness is true.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C038/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 500 ms for isolated work or 1000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C038/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C038/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that no worker starts. Freeze children, revert the `C038` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c039"></a>

## Enforce identity and admission rules (C039)

**Depends on.** C038, C028. Base `main`. Owner `C039` alone writes `cata/c039-auth`. Title `feat(http): enforce identity and admission rules`.

Goal. Validate origins, host, API keys, capacity reservations and per-key deadlines before dispatch. Exclude issuing keys automatically.

**Files.**

- [ ] Own only `src/http/access.cpp`, `src/http/quotas.cpp`, `modules/C039.cmake`, `tests/C039.cmake` and `docs/contracts/C039.md`. Record the path diff.

**Build.**

- [ ] In `src/http/access.cpp`, implement the primary path to omit the configured key. Capture its first successful result.
- [ ] Cover the boundary where operators use a foreign origin. Check that HTTP 403 returns. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C039.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Omit the configured key. Confirm that HTTP 401 returns. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C039.cmake`. Assert that HTTP 401 returns for case 1 and HTTP 429 includes Retry-After for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, omit the configured key. Record absence on trunk if new and verify the completed action on head. Save `C039-01.png`. Pass when HTTP 401 returns on head and prior behavior remains intact.
- [ ] Lane 2. Use a foreign origin. Save `C039-02.png`. Pass when HTTP 403 returns.
- [ ] Lane 3. Exhaust queue capacity. Save `C039-03.png`. Pass when HTTP 429 includes Retry-After.
- [ ] Lane 4. Send an allowed preflight. Save `C039-04.png`. Pass when only configured origins receive CORS headers.
- [ ] Lane 5. In a clean home, omit the configured key twice. Save `C039-05.png`. Pass when HTTP 401 returns on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, use a foreign origin while a second operator runs the primary case. Save `C039-06.png`. Pass when HTTP 403 returns without affecting the other result.
- [ ] Lane 7. After a process restart, exhaust queue capacity. Save `C039-07.png`. Pass when HTTP 429 includes Retry-After with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, send an allowed preflight. Save `C039-08.png`. Pass when only configured origins receive CORS headers without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C039-09.png`. Pass when HTTP 401 returns without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, omit the configured key using the recorded revision. Save `C039-10.png`. Pass when HTTP 401 returns and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to omit the configured key and separately to observe that HTTP 401 returns.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C039/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 500 ms for isolated work or 1000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C039/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C039/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that only configured origins receive CORS headers. Freeze children, revert the `C039` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c040"></a>

## Implement model and slot controls (C040)

**Depends on.** C039, C037, C026, C029. Base `main`. Owner `C040` alone writes `cata/c040-admin`. Title `feat(api): implement model and slot controls`.

Goal. Guard load, unload, settings, VRAM and slot save or restore using owner identity and profile bounds. Exclude external file access.

**Files.**

- [ ] Own only `src/http/control.cpp`, `src/http/slots.cpp`, `modules/C040.cmake`, `tests/C040.cmake` and `docs/contracts/C040.md`. Record the path diff.

**Build.**

- [ ] In `src/http/control.cpp`, implement the primary path to load a known model. Capture its first successful result.
- [ ] Cover the boundary where operators unload during generation. Check that the busy response matches. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C040.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Load a known model. Confirm that the active ID changes. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C040.cmake`. Assert that the active ID changes for case 1 and the active slot stays intact for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, load a known model. Record absence on trunk if new and verify the completed action on head. Save `C040-01.png`. Pass when the active ID changes on head and prior behavior remains intact.
- [ ] Lane 2. Unload during generation. Save `C040-02.png`. Pass when the busy response matches.
- [ ] Lane 3. Restore a foreign snapshot. Save `C040-03.png`. Pass when the active slot stays intact.
- [ ] Lane 4. Save and restore one slot. Save `C040-04.png`. Pass when continuation IDs match.
- [ ] Lane 5. In a clean home, load a known model twice. Save `C040-05.png`. Pass when the active ID changes on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, unload during generation while a second operator runs the primary case. Save `C040-06.png`. Pass when the busy response matches without affecting the other result.
- [ ] Lane 7. After a process restart, restore a foreign snapshot. Save `C040-07.png`. Pass when the active slot stays intact with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, save and restore one slot. Save `C040-08.png`. Pass when continuation IDs match without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C040-09.png`. Pass when the active ID changes without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, load a known model using the recorded revision. Save `C040-10.png`. Pass when the active ID changes and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to load a known model and separately to observe that the active ID changes.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C040/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 8000 ms for isolated work or 16000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C040/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C040/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that continuation IDs match. Freeze children, revert the `C040` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c041"></a>

## Expose redacted server telemetry (C041)

**Depends on.** C039. Base `main`. Owner `C041` alone writes `cata/c041-obs`. Title `feat(api): expose redacted server telemetry`.

Goal. Map health aliases, status, props, slots, request history and negotiated Prometheus metrics. Exclude recording raw prompts.

**Files.**

- [ ] Own only `src/http/metrics.cpp`, `src/http/status.cpp`, `modules/C041.cmake`, `tests/C041.cmake` and `docs/contracts/C041.md`. Record the path diff.

**Build.**

- [ ] In `src/http/metrics.cpp`, implement the primary path to request JSON metrics. Capture its first successful result.
- [ ] Cover the boundary where operators request Prometheus. Check that names match the reference. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C041.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Request JSON metrics. Confirm that counts match completed jobs. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C041.cmake`. Assert that counts match completed jobs for case 1 and state changes are visible for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, request JSON metrics. Record absence on trunk if new and verify the completed action on head. Save `C041-01.png`. Pass when counts match completed jobs on head and prior behavior remains intact.
- [ ] Lane 2. Request Prometheus. Save `C041-02.png`. Pass when names match the reference.
- [ ] Lane 3. Poll while draining. Save `C041-03.png`. Pass when state changes are visible.
- [ ] Lane 4. Submit a canary secret. Save `C041-04.png`. Pass when history omits it.
- [ ] Lane 5. In a clean home, request JSON metrics twice. Save `C041-05.png`. Pass when counts match completed jobs on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, request Prometheus while a second operator runs the primary case. Save `C041-06.png`. Pass when names match the reference without affecting the other result.
- [ ] Lane 7. After a process restart, poll while draining. Save `C041-07.png`. Pass when state changes are visible with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, submit a canary secret. Save `C041-08.png`. Pass when history omits it without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C041-09.png`. Pass when counts match completed jobs without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, request JSON metrics using the recorded revision. Save `C041-10.png`. Pass when counts match completed jobs and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to request JSON metrics and separately to observe that counts match completed jobs.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C041/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 500 ms for isolated work or 1000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C041/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C041/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that history omits it. Freeze children, revert the `C041` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c042"></a>

## Implement raw text completions (C042)

**Depends on.** C039, C025, C011. Base `main`. Owner `C042` alone writes `cata/c042-raw`. Title `feat(api): implement raw text completions`.

Goal. Match raw prompt handling, tokenization routes, context bounds and family-specific completion aliases. Exclude exposing the prototype token-array extension.

**Files.**

- [ ] Own only `src/api/completions.cpp`, `src/api/tokenize.cpp`, `modules/C042.cmake`, `tests/C042.cmake` and `docs/contracts/C042.md`. Record the path diff.

**Build.**

- [ ] In `src/api/completions.cpp`, implement the primary path to send plain text. Capture its first successful result.
- [ ] Cover the boundary where operators send token IDs to /v1/completions. Check that the oracle error matches. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C042.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Send plain text. Confirm that no chat prefix is added. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C042.cmake`. Assert that no chat prefix is added for case 1 and the unsupported option fails for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, send plain text. Record absence on trunk if new and verify the completed action on head. Save `C042-01.png`. Pass when no chat prefix is added on head and prior behavior remains intact.
- [ ] Lane 2. Send token IDs to /v1/completions. Save `C042-02.png`. Pass when the oracle error matches.
- [ ] Lane 3. Request multiple choices. Save `C042-03.png`. Pass when the unsupported option fails.
- [ ] Lane 4. Round trip Unicode. Save `C042-04.png`. Pass when decoded text is unchanged.
- [ ] Lane 5. In a clean home, send plain text twice. Save `C042-05.png`. Pass when no chat prefix is added on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, send token IDs to /v1/completions while a second operator runs the primary case. Save `C042-06.png`. Pass when the oracle error matches without affecting the other result.
- [ ] Lane 7. After a process restart, request multiple choices. Save `C042-07.png`. Pass when the unsupported option fails with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, round trip Unicode. Save `C042-08.png`. Pass when decoded text is unchanged without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C042-09.png`. Pass when no chat prefix is added without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, send plain text using the recorded revision. Save `C042-10.png`. Pass when no chat prefix is added and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to send plain text and separately to observe that no chat prefix is added.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C042/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 3000 ms for isolated work or 6000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C042/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C042/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that decoded text is unchanged. Freeze children, revert the `C042` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c043"></a>

## Implement chat completions (C043)

**Depends on.** C042, C012. Base `main`. Owner `C043` alone writes `cata/c043-chat`. Title `feat(api): implement chat completions`.

Goal. Validate role turns, render the selected template and map usage, reasoning and finish reasons. Exclude streaming chunks.

**Files.**

- [ ] Own only `src/api/chat.cpp`, `src/api/usage.cpp`, `modules/C043.cmake`, `tests/C043.cmake` and `docs/contracts/C043.md`. Record the path diff.

**Build.**

- [ ] In `src/api/chat.cpp`, implement the primary path to post a two-turn conversation. Capture its first successful result.
- [ ] Cover the boundary where operators omit the model cap. Check that the oracle limit applies. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C043.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Post a two-turn conversation. Confirm that the answer and usage match. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C043.cmake`. Assert that the answer and usage match for case 1 and the client sees the same diagnostic for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, post a two-turn conversation. Record absence on trunk if new and verify the completed action on head. Save `C043-01.png`. Pass when the answer and usage match on head and prior behavior remains intact.
- [ ] Lane 2. Omit the model cap. Save `C043-02.png`. Pass when the oracle limit applies.
- [ ] Lane 3. Overflow context. Save `C043-03.png`. Pass when the client sees the same diagnostic.
- [ ] Lane 4. Stop at a delimiter. Save `C043-04.png`. Pass when the output omits it.
- [ ] Lane 5. In a clean home, post a two-turn conversation twice. Save `C043-05.png`. Pass when the answer and usage match on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, omit the model cap while a second operator runs the primary case. Save `C043-06.png`. Pass when the oracle limit applies without affecting the other result.
- [ ] Lane 7. After a process restart, overflow context. Save `C043-07.png`. Pass when the client sees the same diagnostic with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, stop at a delimiter. Save `C043-08.png`. Pass when the output omits it without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C043-09.png`. Pass when the answer and usage match without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, post a two-turn conversation using the recorded revision. Save `C043-10.png`. Pass when the answer and usage match and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to post a two-turn conversation and separately to observe that the answer and usage match.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C043/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 5000 ms for isolated work or 10000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C043/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C043/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that the output omits it. Freeze children, revert the `C043` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c044"></a>

## Propagate token events and disconnects (C044)

**Depends on.** C043, C027. Base `main`. Owner `C044` alone writes `cata/c044-sse`. Title `feat(stream): propagate token events and disconnects`.

Goal. Emit ordered chat and completion chunks with bounded backpressure, terminal usage and cancellation. Exclude tool argument deltas.

**Files.**

- [ ] Own only `src/api/events.cpp`, `src/http/stream.cpp`, `modules/C044.cmake`, `tests/C044.cmake` and `docs/contracts/C044.md`. Record the path diff.

**Build.**

- [ ] In `src/api/events.cpp`, implement the primary path to stream a Unicode answer. Capture its first successful result.
- [ ] Cover the boundary where operators request usage. Check that the last usage chunk has empty choices. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C044.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Stream a Unicode answer. Confirm that joined bytes equal nonstream output. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C044.cmake`. Assert that joined bytes equal nonstream output for case 1 and the slot returns to idle for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, stream a Unicode answer. Record absence on trunk if new and verify the completed action on head. Save `C044-01.png`. Pass when joined bytes equal nonstream output on head and prior behavior remains intact.
- [ ] Lane 2. Request usage. Save `C044-02.png`. Pass when the last usage chunk has empty choices.
- [ ] Lane 3. Close early. Save `C044-03.png`. Pass when the slot returns to idle.
- [ ] Lane 4. Pause reads. Save `C044-04.png`. Pass when memory stays within the configured cap.
- [ ] Lane 5. In a clean home, stream a Unicode answer twice. Save `C044-05.png`. Pass when joined bytes equal nonstream output on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, request usage while a second operator runs the primary case. Save `C044-06.png`. Pass when the last usage chunk has empty choices without affecting the other result.
- [ ] Lane 7. After a process restart, close early. Save `C044-07.png`. Pass when the slot returns to idle with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, pause reads. Save `C044-08.png`. Pass when memory stays within the configured cap without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C044-09.png`. Pass when joined bytes equal nonstream output without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, stream a Unicode answer using the recorded revision. Save `C044-10.png`. Pass when joined bytes equal nonstream output and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to stream a Unicode answer and separately to observe that joined bytes equal nonstream output.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C044/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 5000 ms for isolated work or 10000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C044/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C044/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that memory stays within the configured cap. Freeze children, revert the `C044` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c045"></a>

## Preserve declared tool calls (C045)

**Depends on.** C044, C013. Base `main`. Owner `C045` alone writes `cata/c045-tools`. Title `feat(api): preserve declared tool calls`.

Goal. Parse family tool markup and assemble stable call IDs and incremental arguments. Exclude running arbitrary model-supplied commands.

**Files.**

- [ ] Own only `src/api/tools.cpp`, `src/api/tool_events.cpp`, `modules/C045.cmake`, `tests/C045.cmake` and `docs/contracts/C045.md`. Record the path diff.

**Build.**

- [ ] In `src/api/tools.cpp`, implement the primary path to declare two tools. Capture its first successful result.
- [ ] Cover the boundary where operators emit an undeclared name. Check that the reference text fallback appears. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C045.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Declare two tools. Confirm that calls retain their indices. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C045.cmake`. Assert that calls retain their indices for case 1 and deltas reconstruct the exact object for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, declare two tools. Record absence on trunk if new and verify the completed action on head. Save `C045-01.png`. Pass when calls retain their indices on head and prior behavior remains intact.
- [ ] Lane 2. Emit an undeclared name. Save `C045-02.png`. Pass when the reference text fallback appears.
- [ ] Lane 3. Split JSON arguments. Save `C045-03.png`. Pass when deltas reconstruct the exact object.
- [ ] Lane 4. Submit a tool result. Save `C045-04.png`. Pass when it binds to the matching ID.
- [ ] Lane 5. In a clean home, declare two tools twice. Save `C045-05.png`. Pass when calls retain their indices on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, emit an undeclared name while a second operator runs the primary case. Save `C045-06.png`. Pass when the reference text fallback appears without affecting the other result.
- [ ] Lane 7. After a process restart, split JSON arguments. Save `C045-07.png`. Pass when deltas reconstruct the exact object with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, submit a tool result. Save `C045-08.png`. Pass when it binds to the matching ID without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C045-09.png`. Pass when calls retain their indices without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, declare two tools using the recorded revision. Save `C045-10.png`. Pass when calls retain their indices and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to declare two tools and separately to observe that calls retain their indices.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C045/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 5000 ms for isolated work or 10000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C045/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C045/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that it binds to the matching ID. Freeze children, revert the `C045` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c046"></a>

## Validate structured outputs (C046)

**Depends on.** C043. Base `main`. Owner `C046` alone writes `cata/c046-json`. Title `feat(api): validate structured outputs`.

Goal. Validate supported JSON schemas and distinguish generation failure from bad input. Exclude changing sampling defaults.

**Files.**

- [ ] Own only `src/api/structured.cpp`, `src/api/schema.cpp`, `modules/C046.cmake`, `tests/C046.cmake` and `docs/contracts/C046.md`. Record the path diff.

**Build.**

- [ ] In `src/api/structured.cpp`, implement the primary path to return a valid object. Capture its first successful result.
- [ ] Cover the boundary where operators submit a malformed schema. Check that HTTP 400 returns. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C046.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Return a valid object. Confirm that the schema accepts it. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C046.cmake`. Assert that the schema accepts it for case 1 and HTTP 502 returns for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, return a valid object. Record absence on trunk if new and verify the completed action on head. Save `C046-01.png`. Pass when the schema accepts it on head and prior behavior remains intact.
- [ ] Lane 2. Submit a malformed schema. Save `C046-02.png`. Pass when HTTP 400 returns.
- [ ] Lane 3. Generate invalid structured text. Save `C046-03.png`. Pass when HTTP 502 returns.
- [ ] Lane 4. Combine tools and strict JSON. Save `C046-04.png`. Pass when the invalid combination is rejected.
- [ ] Lane 5. In a clean home, return a valid object twice. Save `C046-05.png`. Pass when the schema accepts it on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, submit a malformed schema while a second operator runs the primary case. Save `C046-06.png`. Pass when HTTP 400 returns without affecting the other result.
- [ ] Lane 7. After a process restart, generate invalid structured text. Save `C046-07.png`. Pass when HTTP 502 returns with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, combine tools and strict JSON. Save `C046-08.png`. Pass when the invalid combination is rejected without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C046-09.png`. Pass when the schema accepts it without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, return a valid object using the recorded revision. Save `C046-10.png`. Pass when the schema accepts it and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to return a valid object and separately to observe that the schema accepts it.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C046/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 5000 ms for isolated work or 10000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C046/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C046/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that the invalid combination is rejected. Freeze children, revert the `C046` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c047"></a>

## Translate stateless Responses requests (C047)

**Depends on.** C045, C046. Base `main`. Owner `C047` alone writes `cata/c047-resp`. Title `feat(api): translate stateless Responses requests`.

Goal. Convert input items and typed streamed output events for /v1/responses. Exclude server-side response persistence.

**Files.**

- [ ] Own only `src/api/responses.cpp`, `src/api/items.cpp`, `modules/C047.cmake`, `tests/C047.cmake` and `docs/contracts/C047.md`. Record the path diff.

**Build.**

- [ ] In `src/api/responses.cpp`, implement the primary path to submit text items. Capture its first successful result.
- [ ] Cover the boundary where operators stream a function call. Check that argument events retain order. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C047.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Submit text items. Confirm that the final response contains matching output. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C047.cmake`. Assert that the final response contains matching output for case 1 and HTTP 404 returns for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, submit text items. Record absence on trunk if new and verify the completed action on head. Save `C047-01.png`. Pass when the final response contains matching output on head and prior behavior remains intact.
- [ ] Lane 2. Stream a function call. Save `C047-02.png`. Pass when argument events retain order.
- [ ] Lane 3. Fetch a prior response. Save `C047-03.png`. Pass when HTTP 404 returns.
- [ ] Lane 4. Request unsupported storage. Save `C047-04.png`. Pass when the reference error matches.
- [ ] Lane 5. In a clean home, submit text items twice. Save `C047-05.png`. Pass when the final response contains matching output on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, stream a function call while a second operator runs the primary case. Save `C047-06.png`. Pass when argument events retain order without affecting the other result.
- [ ] Lane 7. After a process restart, fetch a prior response. Save `C047-07.png`. Pass when HTTP 404 returns with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, request unsupported storage. Save `C047-08.png`. Pass when the reference error matches without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C047-09.png`. Pass when the final response contains matching output without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, submit text items using the recorded revision. Save `C047-10.png`. Pass when the final response contains matching output and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to submit text items and separately to observe that the final response contains matching output.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C047/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 5000 ms for isolated work or 10000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C047/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C047/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that the reference error matches. Freeze children, revert the `C047` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c048"></a>

## Translate Anthropic messages (C048)

**Depends on.** C045. Base `main`. Owner `C048` alone writes `cata/c048-anth`. Title `feat(api): translate Anthropic messages`.

Goal. Map content blocks, thinking, token counting, aliases, streaming and error envelopes. Exclude provider-specific credential storage.

**Files.**

- [ ] Own only `src/api/messages.cpp`, `src/api/blocks.cpp`, `modules/C048.cmake`, `tests/C048.cmake` and `docs/contracts/C048.md`. Record the path diff.

**Build.**

- [ ] In `src/api/messages.cpp`, implement the primary path to count tokens. Capture its first successful result.
- [ ] Cover the boundary where operators stream a tool result. Check that block boundaries match. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C048.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Count tokens. Confirm that the template count agrees. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C048.cmake`. Assert that the template count agrees for case 1 and the request ID and error shape match for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, count tokens. Record absence on trunk if new and verify the completed action on head. Save `C048-01.png`. Pass when the template count agrees on head and prior behavior remains intact.
- [ ] Lane 2. Stream a tool result. Save `C048-02.png`. Pass when block boundaries match.
- [ ] Lane 3. Exceed context. Save `C048-03.png`. Pass when the request ID and error shape match.
- [ ] Lane 4. Call the duplicated v1 alias. Save `C048-04.png`. Pass when the canonical response matches.
- [ ] Lane 5. In a clean home, count tokens twice. Save `C048-05.png`. Pass when the template count agrees on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, stream a tool result while a second operator runs the primary case. Save `C048-06.png`. Pass when block boundaries match without affecting the other result.
- [ ] Lane 7. After a process restart, exceed context. Save `C048-07.png`. Pass when the request ID and error shape match with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, call the duplicated v1 alias. Save `C048-08.png`. Pass when the canonical response matches without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C048-09.png`. Pass when the template count agrees without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, count tokens using the recorded revision. Save `C048-10.png`. Pass when the template count agrees and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to count tokens and separately to observe that the template count agrees.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C048/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 5000 ms for isolated work or 10000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C048/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C048/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that the canonical response matches. Freeze children, revert the `C048` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c049"></a>

## Expose local management over stdio (C049)

**Depends on.** C040, C041. Base `main`. Owner `C049` alone writes `cata/c049-mcpin`. Title `feat(mcp): expose local management over stdio`.

Goal. Negotiate supported revisions and dispatch only declared management tools within approved roots. Exclude remote management listeners.

**Files.**

- [ ] Own only `src/mcp/control.cpp`, `src/mcp/schema.json`, `modules/C049.cmake`, `tests/C049.cmake` and `docs/contracts/C049.md`. Record the path diff.

**Build.**

- [ ] In `src/mcp/control.cpp`, implement the primary path to initialize a supported revision. Capture its first successful result.
- [ ] Cover the boundary where operators request status. Check that text and structured results agree. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C049.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Initialize a supported revision. Confirm that the expected tools appear. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C049.cmake`. Assert that the expected tools appear for case 1 and no file changes for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, initialize a supported revision. Record absence on trunk if new and verify the completed action on head. Save `C049-01.png`. Pass when the expected tools appear on head and prior behavior remains intact.
- [ ] Lane 2. Request status. Save `C049-02.png`. Pass when text and structured results agree.
- [ ] Lane 3. Pass a path outside the allowed root. Save `C049-03.png`. Pass when no file changes.
- [ ] Lane 4. Stop an unrelated PID. Save `C049-04.png`. Pass when the process stays alive.
- [ ] Lane 5. In a clean home, initialize a supported revision twice. Save `C049-05.png`. Pass when the expected tools appear on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, request status while a second operator runs the primary case. Save `C049-06.png`. Pass when text and structured results agree without affecting the other result.
- [ ] Lane 7. After a process restart, pass a path outside the allowed root. Save `C049-07.png`. Pass when no file changes with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, stop an unrelated PID. Save `C049-08.png`. Pass when the process stays alive without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C049-09.png`. Pass when the expected tools appear without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, initialize a supported revision using the recorded revision. Save `C049-10.png`. Pass when the expected tools appear and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to initialize a supported revision and separately to observe that the expected tools appear.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C049/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 3000 ms for isolated work or 6000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C049/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C049/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that the process stays alive. Freeze children, revert the `C049` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c050"></a>

## Call configured tool servers (C050)

**Depends on.** C045, C039. Base `main`. Owner `C050` alone writes `cata/c050-mcpout`. Title `feat(mcp): call configured tool servers`.

Goal. Bind namespaced tools to opt-in requests over stdio or streamable HTTP with time and size limits. Exclude automatic discovery of local secrets.

**Files.**

- [ ] Own only `src/mcp/hub.cpp`, `src/mcp/transports.cpp`, `modules/C050.cmake`, `tests/C050.cmake` and `docs/contracts/C050.md`. Record the path diff.

**Build.**

- [ ] In `src/mcp/hub.cpp`, implement the primary path to leave opt-in unset. Capture its first successful result.
- [ ] Cover the boundary where operators enable two identical names. Check that prefixes disambiguate them. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C050.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Leave opt-in unset. Confirm that no server receives a request. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C050.cmake`. Assert that no server receives a request for case 1 and the next request works for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, leave opt-in unset. Record absence on trunk if new and verify the completed action on head. Save `C050-01.png`. Pass when no server receives a request on head and prior behavior remains intact.
- [ ] Lane 2. Enable two identical names. Save `C050-02.png`. Pass when prefixes disambiguate them.
- [ ] Lane 3. Cancel a long call. Save `C050-03.png`. Pass when the next request works.
- [ ] Lane 4. Enable offline mode. Save `C050-04.png`. Pass when no external tool starts.
- [ ] Lane 5. In a clean home, leave opt-in unset twice. Save `C050-05.png`. Pass when no server receives a request on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, enable two identical names while a second operator runs the primary case. Save `C050-06.png`. Pass when prefixes disambiguate them without affecting the other result.
- [ ] Lane 7. After a process restart, cancel a long call. Save `C050-07.png`. Pass when the next request works with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, enable offline mode. Save `C050-08.png`. Pass when no external tool starts without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C050-09.png`. Pass when no server receives a request without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, leave opt-in unset using the recorded revision. Save `C050-10.png`. Pass when no server receives a request and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to leave opt-in unset and separately to observe that no server receives a request.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C050/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 5000 ms for isolated work or 10000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C050/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C050/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that no external tool starts. Freeze children, revert the `C050` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c051"></a>

## Bind images to inference requests (C051)

**Depends on.** C024, C043. Base `main`. Owner `C051` alone writes `cata/c051-vision`. Title `feat(vision): bind images to inference requests`.

Goal. Validate dimensions and media roles and bind projector embeddings to the correct prompt positions. Exclude image synthesis.

**Files.**

- [ ] Own only `src/media/vision.cpp`, `src/media/projector.cpp`, `modules/C051.cmake`, `tests/C051.cmake` and `docs/contracts/C051.md`. Record the path diff.

**Build.**

- [ ] In `src/media/vision.cpp`, implement the primary path to submit one approved picture. Capture its first successful result.
- [ ] Cover the boundary where operators swap two images. Check that position mapping follows input order. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C051.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Submit one approved picture. Confirm that the image-conditioned answer matches the fixture. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C051.cmake`. Assert that the image-conditioned answer matches the fixture for case 1 and the model reports unsupported vision for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, submit one approved picture. Record absence on trunk if new and verify the completed action on head. Save `C051-01.png`. Pass when the image-conditioned answer matches the fixture on head and prior behavior remains intact.
- [ ] Lane 2. Swap two images. Save `C051-02.png`. Pass when position mapping follows input order.
- [ ] Lane 3. Omit the projector. Save `C051-03.png`. Pass when the model reports unsupported vision.
- [ ] Lane 4. Exceed pixel limits. Save `C051-04.png`. Pass when decode never starts.
- [ ] Lane 5. In a clean home, submit one approved picture twice. Save `C051-05.png`. Pass when the image-conditioned answer matches the fixture on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, swap two images while a second operator runs the primary case. Save `C051-06.png`. Pass when position mapping follows input order without affecting the other result.
- [ ] Lane 7. After a process restart, omit the projector. Save `C051-07.png`. Pass when the model reports unsupported vision with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, exceed pixel limits. Save `C051-08.png`. Pass when decode never starts without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C051-09.png`. Pass when the image-conditioned answer matches the fixture without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, submit one approved picture using the recorded revision. Save `C051-10.png`. Pass when the image-conditioned answer matches the fixture and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to submit one approved picture and separately to observe that the image-conditioned answer matches the fixture.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C051/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 15000 ms for isolated work or 30000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C051/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C051/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that decode never starts. Freeze children, revert the `C051` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c052"></a>

## Scope tool media to sessions (C052)

**Depends on.** C051, C050. Base `main`. Owner `C052` alone writes `cata/c052-media`. Title `feat(mcp): scope tool media to sessions`.

Goal. Store permitted image results by digest and serve authenticated references with expiry. Exclude serving arbitrary local paths.

**Files.**

- [ ] Own only `src/media/cache.cpp`, `src/mcp/images.cpp`, `modules/C052.cmake`, `tests/C052.cmake` and `docs/contracts/C052.md`. Record the path diff.

**Build.**

- [ ] In `src/media/cache.cpp`, implement the primary path to return a supported PNG. Capture its first successful result.
- [ ] Cover the boundary where operators lose the cache entry. Check that a text note replaces it. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C052.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Return a supported PNG. Confirm that the next turn resolves the reference. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C052.cmake`. Assert that the next turn resolves the reference for case 1 and the request fails for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, return a supported PNG. Record absence on trunk if new and verify the completed action on head. Save `C052-01.png`. Pass when the next turn resolves the reference on head and prior behavior remains intact.
- [ ] Lane 2. Lose the cache entry. Save `C052-02.png`. Pass when a text note replaces it.
- [ ] Lane 3. Request an invalid basename. Save `C052-03.png`. Pass when the request fails.
- [ ] Lane 4. Omit authorization. Save `C052-04.png`. Pass when no image bytes return.
- [ ] Lane 5. In a clean home, return a supported PNG twice. Save `C052-05.png`. Pass when the next turn resolves the reference on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, lose the cache entry while a second operator runs the primary case. Save `C052-06.png`. Pass when a text note replaces it without affecting the other result.
- [ ] Lane 7. After a process restart, request an invalid basename. Save `C052-07.png`. Pass when the request fails with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, omit authorization. Save `C052-08.png`. Pass when no image bytes return without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C052-09.png`. Pass when the next turn resolves the reference without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, return a supported PNG using the recorded revision. Save `C052-10.png`. Pass when the next turn resolves the reference and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to return a supported PNG and separately to observe that the next turn resolves the reference.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C052/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 5000 ms for isolated work or 10000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C052/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C052/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that no image bytes return. Freeze children, revert the `C052` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c053"></a>

## Generate images with native workers (C053)

**Depends on.** C039, C024. Base `main`. Owner `C053` alone writes `cata/c053-imgen`. Title `feat(media): generate images with native workers`.

Goal. Implement the pinned image generation route with bounded output and cancellable jobs. Exclude treating vision encoders as generators.

**Files.**

- [ ] Own only `src/media/generate.cpp`, `src/api/images.cpp`, `modules/C053.cmake`, `tests/C053.cmake` and `docs/contracts/C053.md`. Record the path diff.

**Build.**

- [ ] In `src/media/generate.cpp`, implement the primary path to generate a seeded shape fixture. Capture its first successful result.
- [ ] Cover the boundary where operators request an unsupported size. Check that no allocation occurs. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C053.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Generate a seeded shape fixture. Confirm that dimensions match. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C053.cmake`. Assert that dimensions match for case 1 and partial output stays private for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, generate a seeded shape fixture. Record absence on trunk if new and verify the completed action on head. Save `C053-01.png`. Pass when dimensions match on head and prior behavior remains intact.
- [ ] Lane 2. Request an unsupported size. Save `C053-02.png`. Pass when no allocation occurs.
- [ ] Lane 3. Cancel during generation. Save `C053-03.png`. Pass when partial output stays private.
- [ ] Lane 4. Use an incompatible model. Save `C053-04.png`. Pass when the client sees an actionable error.
- [ ] Lane 5. In a clean home, generate a seeded shape fixture twice. Save `C053-05.png`. Pass when dimensions match on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, request an unsupported size while a second operator runs the primary case. Save `C053-06.png`. Pass when no allocation occurs without affecting the other result.
- [ ] Lane 7. After a process restart, cancel during generation. Save `C053-07.png`. Pass when partial output stays private with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, use an incompatible model. Save `C053-08.png`. Pass when the client sees an actionable error without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C053-09.png`. Pass when dimensions match without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, generate a seeded shape fixture using the recorded revision. Save `C053-10.png`. Pass when dimensions match and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to generate a seeded shape fixture and separately to observe that dimensions match.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C053/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 120000 ms for isolated work or 240000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C053/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C053/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that the client sees an actionable error. Freeze children, revert the `C053` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c054"></a>

## Expose native command grammar (C054)

**Depends on.** C041, C042, C029. Base `main`. Owner `C054` alone writes `cata/c054-cli`. Title `feat(cli): expose native command grammar`.

Goal. Route help, completion, status, logs and errors through a shared command registry with versioned JSON. Exclude interactive chat.

**Files.**

- [ ] Own only `src/cli/main.cpp`, `src/cli/commands.cpp`, `src/cli/completion.cpp`, `modules/C054.cmake`, `tests/C054.cmake` and `docs/contracts/C054.md`. Record the path diff.

**Build.**

- [ ] In `src/cli/main.cpp`, implement the primary path to run cata status --json. Capture its first successful result.
- [ ] Cover the boundary where operators generate fish completions. Check that registered flags appear. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C054.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Run cata status --json. Confirm that the model identity matches telemetry. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C054.cmake`. Assert that the model identity matches telemetry for case 1 and exit 2 is visible for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, run cata status --json. Record absence on trunk if new and verify the completed action on head. Save `C054-01.png`. Pass when the model identity matches telemetry on head and prior behavior remains intact.
- [ ] Lane 2. Generate fish completions. Save `C054-02.png`. Pass when registered flags appear.
- [ ] Lane 3. Pass an unknown option. Save `C054-03.png`. Pass when exit 2 is visible.
- [ ] Lane 4. Combine quiet and logs. Save `C054-04.png`. Pass when requested rows remain.
- [ ] Lane 5. In a clean home, run cata status --json twice. Save `C054-05.png`. Pass when the model identity matches telemetry on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, generate fish completions while a second operator runs the primary case. Save `C054-06.png`. Pass when registered flags appear without affecting the other result.
- [ ] Lane 7. After a process restart, pass an unknown option. Save `C054-07.png`. Pass when exit 2 is visible with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, combine quiet and logs. Save `C054-08.png`. Pass when requested rows remain without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C054-09.png`. Pass when the model identity matches telemetry without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, run cata status --json using the recorded revision. Save `C054-10.png`. Pass when the model identity matches telemetry and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to run cata status --json and separately to observe that the model identity matches telemetry.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C054/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 1000 ms for isolated work or 2000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C054/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C054/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that requested rows remain. Freeze children, revert the `C054` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c055"></a>

## Own local runtime transitions (C055)

**Depends on.** C054, C040. Base `main`. Owner `C055` alone writes `cata/c055-run`. Title `feat(cli): own local runtime transitions`.

Goal. Implement serve planning, JSONL lifecycle, ready files, instance guards, drain and parent death handling. Exclude stopping unowned servers.

**Files.**

- [ ] Own only `src/cli/runtime.cpp`, `src/cli/serve.cpp`, `modules/C055.cmake`, `tests/C055.cmake` and `docs/contracts/C055.md`. Record the path diff.

**Build.**

- [ ] In `src/cli/runtime.cpp`, implement the primary path to serve with a private ready file. Capture its first successful result.
- [ ] Cover the boundary where operators submit a stale owner ID. Check that the server stays alive. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C055.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Serve with a private ready file. Confirm that the ready event matches its port. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C055.cmake`. Assert that the ready event matches its port for case 1 and the lifecycle ends drained for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, serve with a private ready file. Record absence on trunk if new and verify the completed action on head. Save `C055-01.png`. Pass when the ready event matches its port on head and prior behavior remains intact.
- [ ] Lane 2. Submit a stale owner ID. Save `C055-02.png`. Pass when the server stays alive.
- [ ] Lane 3. Send SIGTERM. Save `C055-03.png`. Pass when the lifecycle ends drained.
- [ ] Lane 4. Kill the parent. Save `C055-04.png`. Pass when the owned worker exits.
- [ ] Lane 5. In a clean home, serve with a private ready file twice. Save `C055-05.png`. Pass when the ready event matches its port on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, submit a stale owner ID while a second operator runs the primary case. Save `C055-06.png`. Pass when the server stays alive without affecting the other result.
- [ ] Lane 7. After a process restart, send SIGTERM. Save `C055-07.png`. Pass when the lifecycle ends drained with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, kill the parent. Save `C055-08.png`. Pass when the owned worker exits without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C055-09.png`. Pass when the ready event matches its port without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, serve with a private ready file using the recorded revision. Save `C055-10.png`. Pass when the ready event matches its port and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to serve with a private ready file and separately to observe that the ready event matches its port.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C055/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 8000 ms for isolated work or 16000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C055/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C055/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that the owned worker exits. Freeze children, revert the `C055` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c056"></a>

## Manage model inventory and downloads (C056)

**Depends on.** C054, C037. Base `main`. Owner `C056` alone writes `cata/c056-modelcli`. Title `feat(cli): manage model inventory and downloads`.

Goal. Expose scan, import plans, component verification, install, pause, resume, cancel and custom removal. Exclude moving data folders.

**Files.**

- [ ] Own only `src/cli/models.cpp`, `src/cli/downloads.cpp`, `modules/C056.cmake`, `tests/C056.cmake` and `docs/contracts/C056.md`. Record the path diff.

**Build.**

- [ ] In `src/cli/models.cpp`, implement the primary path to inspect an invalid profile. Capture its first successful result.
- [ ] Cover the boundary where operators list served models. Check that installed-only entries stay absent. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C056.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Inspect an invalid profile. Confirm that its error remains visible. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C056.cmake`. Assert that its error remains visible for case 1 and progress survives restart for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, inspect an invalid profile. Record absence on trunk if new and verify the completed action on head. Save `C056-01.png`. Pass when its error remains visible on head and prior behavior remains intact.
- [ ] Lane 2. List served models. Save `C056-02.png`. Pass when installed-only entries stay absent.
- [ ] Lane 3. Pause a local transfer. Save `C056-03.png`. Pass when progress survives restart.
- [ ] Lane 4. Remove an official build. Save `C056-04.png`. Pass when the custom-only action refuses it.
- [ ] Lane 5. In a clean home, inspect an invalid profile twice. Save `C056-05.png`. Pass when its error remains visible on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, list served models while a second operator runs the primary case. Save `C056-06.png`. Pass when installed-only entries stay absent without affecting the other result.
- [ ] Lane 7. After a process restart, pause a local transfer. Save `C056-07.png`. Pass when progress survives restart with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, remove an official build. Save `C056-08.png`. Pass when the custom-only action refuses it without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C056-09.png`. Pass when its error remains visible without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, inspect an invalid profile using the recorded revision. Save `C056-10.png`. Pass when its error remains visible and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to inspect an invalid profile and separately to observe that its error remains visible.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C056/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 3000 ms for isolated work or 6000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C056/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C056/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that the custom-only action refuses it. Freeze children, revert the `C056` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c057"></a>

## Journal directory moves and resets (C057)

**Depends on.** C056. Base `main`. Owner `C057` alone writes `cata/c057-move`. Title `feat(models): journal directory moves and resets`.

Goal. Plan and journal folder migration, leave, reset, backup and variant upgrades with free-space checks. Exclude deleting the original without approval.

**Files.**

- [ ] Own only `src/models/move.cpp`, `src/cli/move.cpp`, `modules/C057.cmake`, `tests/C057.cmake` and `docs/contracts/C057.md`. Record the path diff.

**Build.**

- [ ] In `src/models/move.cpp`, implement the primary path to preview a move. Capture its first successful result.
- [ ] Cover the boundary where operators interrupt mid-copy. Check that resume verifies existing bytes. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C057.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Preview a move. Confirm that no bytes change. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C057.cmake`. Assert that no bytes change for case 1 and its files remain for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, preview a move. Record absence on trunk if new and verify the completed action on head. Save `C057-01.png`. Pass when no bytes change on head and prior behavior remains intact.
- [ ] Lane 2. Interrupt mid-copy. Save `C057-02.png`. Pass when resume verifies existing bytes.
- [ ] Lane 3. Leave the old directory. Save `C057-03.png`. Pass when its files remain.
- [ ] Lane 4. Reset test settings. Save `C057-04.png`. Pass when weights and profiles survive.
- [ ] Lane 5. In a clean home, preview a move twice. Save `C057-05.png`. Pass when no bytes change on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, interrupt mid-copy while a second operator runs the primary case. Save `C057-06.png`. Pass when resume verifies existing bytes without affecting the other result.
- [ ] Lane 7. After a process restart, leave the old directory. Save `C057-07.png`. Pass when its files remain with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, reset test settings. Save `C057-08.png`. Pass when weights and profiles survive without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C057-09.png`. Pass when no bytes change without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, preview a move using the recorded revision. Save `C057-10.png`. Pass when no bytes change and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to preview a move and separately to observe that no bytes change.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C057/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 8000 ms for isolated work or 16000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C057/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C057/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that weights and profiles survive. Freeze children, revert the `C057` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c058"></a>

## Manage versioned connections and profiles (C058)

**Depends on.** C055, C014. Base `main`. Owner `C058` alone writes `cata/c058-profile`. Title `feat(cli): manage versioned connections and profiles`.

Goal. Implement precedence, profile history, revision guards, rollback and dry-run connector setup. Exclude embedding secret values.

**Files.**

- [ ] Own only `src/cli/profile.cpp`, `src/state/connections.cpp`, `modules/C058.cmake`, `tests/C058.cmake` and `docs/contracts/C058.md`. Record the path diff.

**Build.**

- [ ] In `src/cli/profile.cpp`, implement the primary path to override an environment connection. Capture its first successful result.
- [ ] Cover the boundary where operators print a saved connection. Check that only its environment key name appears. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C058.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Override an environment connection. Confirm that the explicit URL wins. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C058.cmake`. Assert that the explicit URL wins for case 1 and the writer refuses for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, override an environment connection. Record absence on trunk if new and verify the completed action on head. Save `C058-01.png`. Pass when the explicit URL wins on head and prior behavior remains intact.
- [ ] Lane 2. Print a saved connection. Save `C058-02.png`. Pass when only its environment key name appears.
- [ ] Lane 3. Edit from a stale revision. Save `C058-03.png`. Pass when the writer refuses.
- [ ] Lane 4. Rollback a preset. Save `C058-04.png`. Pass when the previous launch parameters return.
- [ ] Lane 5. In a clean home, override an environment connection twice. Save `C058-05.png`. Pass when the explicit URL wins on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, print a saved connection while a second operator runs the primary case. Save `C058-06.png`. Pass when only its environment key name appears without affecting the other result.
- [ ] Lane 7. After a process restart, edit from a stale revision. Save `C058-07.png`. Pass when the writer refuses with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, rollback a preset. Save `C058-08.png`. Pass when the previous launch parameters return without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C058-09.png`. Pass when the explicit URL wins without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, override an environment connection using the recorded revision. Save `C058-10.png`. Pass when the explicit URL wins and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to override an environment connection and separately to observe that the explicit URL wins.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C058/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 1500 ms for isolated work or 3000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C058/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C058/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that the previous launch parameters return. Freeze children, revert the `C058` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c059"></a>

## Guide launch and monitoring (C059)

**Depends on.** C058, C056. Base `main`. Owner `C059` alone writes `cata/c059-tui`. Title `feat(cli): guide launch and monitoring`.

Goal. Drive setup, doctor, profile selection, live monitor and noninteractive snapshots through one state model. Exclude changing default hardware budgets.

**Files.**

- [ ] Own only `src/cli/launch.cpp`, `src/cli/monitor.cpp`, `modules/C059.cmake`, `tests/C059.cmake` and `docs/contracts/C059.md`. Record the path diff.

**Build.**

- [ ] In `src/cli/launch.cpp`, implement the primary path to resize a PTY. Capture its first successful result.
- [ ] Cover the boundary where operators interrupt setup. Check that nothing starts. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C059.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Resize a PTY. Confirm that the selected model stays visible. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C059.cmake`. Assert that the selected model stays visible for case 1 and one snapshot appears for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, resize a PTY. Record absence on trunk if new and verify the completed action on head. Save `C059-01.png`. Pass when the selected model stays visible on head and prior behavior remains intact.
- [ ] Lane 2. Interrupt setup. Save `C059-02.png`. Pass when nothing starts.
- [ ] Lane 3. Run monitor once. Save `C059-03.png`. Pass when one snapshot appears.
- [ ] Lane 4. Disconnect the endpoint. Save `C059-04.png`. Pass when the monitor reports offline.
- [ ] Lane 5. In a clean home, resize a PTY twice. Save `C059-05.png`. Pass when the selected model stays visible on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, interrupt setup while a second operator runs the primary case. Save `C059-06.png`. Pass when nothing starts without affecting the other result.
- [ ] Lane 7. After a process restart, run monitor once. Save `C059-07.png`. Pass when one snapshot appears with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, disconnect the endpoint. Save `C059-08.png`. Pass when the monitor reports offline without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C059-09.png`. Pass when the selected model stays visible without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, resize a PTY using the recorded revision. Save `C059-10.png`. Pass when the selected model stays visible and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to resize a PTY and separately to observe that the selected model stays visible.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C059/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 2000 ms for isolated work or 4000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C059/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C059/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that the monitor reports offline. Freeze children, revert the `C059` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c060"></a>

## Stream interactive chat (C060)

**Depends on.** C054, C044. Base `main`. Owner `C060` alone writes `cata/c060-talk`. Title `feat(cli): stream interactive chat`.

Goal. Render UTF-8 turns, one-shot input, JSON output and interrupt handling without losing the next prompt. Exclude desktop persistence.

**Files.**

- [ ] Own only `src/cli/chat.cpp`, `src/cli/output.cpp`, `modules/C060.cmake`, `tests/C060.cmake` and `docs/contracts/C060.md`. Record the path diff.

**Build.**

- [ ] In `src/cli/chat.cpp`, implement the primary path to pipe a question. Capture its first successful result.
- [ ] Cover the boundary where operators split Unicode chunks. Check that the glyph appears once. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C060.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Pipe a question. Confirm that one answer reaches stdout. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C060.cmake`. Assert that one answer reaches stdout for case 1 and generation stops for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, pipe a question. Record absence on trunk if new and verify the completed action on head. Save `C060-01.png`. Pass when one answer reaches stdout on head and prior behavior remains intact.
- [ ] Lane 2. Split Unicode chunks. Save `C060-02.png`. Pass when the glyph appears once.
- [ ] Lane 3. Interrupt a stream. Save `C060-03.png`. Pass when generation stops.
- [ ] Lane 4. Ask a second question. Save `C060-04.png`. Pass when only committed history remains.
- [ ] Lane 5. In a clean home, pipe a question twice. Save `C060-05.png`. Pass when one answer reaches stdout on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, split Unicode chunks while a second operator runs the primary case. Save `C060-06.png`. Pass when the glyph appears once without affecting the other result.
- [ ] Lane 7. After a process restart, interrupt a stream. Save `C060-07.png`. Pass when generation stops with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, ask a second question. Save `C060-08.png`. Pass when only committed history remains without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C060-09.png`. Pass when one answer reaches stdout without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, pipe a question using the recorded revision. Save `C060-10.png`. Pass when one answer reaches stdout and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to pipe a question and separately to observe that one answer reaches stdout.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C060/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 5000 ms for isolated work or 10000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C060/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C060/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that only committed history remains. Freeze children, revert the `C060` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c061"></a>

## Review and apply hardware calibration (C061)

**Depends on.** C059, C030, C007. Base `main`. Owner `C061` alone writes `cata/c061-tune`. Title `feat(cli): review and apply hardware calibration`.

Goal. Compare topology, draft, split, time-skip and tuning presets and apply only a reviewed device-specific result. Exclude implicit retuning.

**Files.**

- [ ] Own only `src/cli/tune.cpp`, `src/planner/calibrate.cpp`, `modules/C061.cmake`, `tests/C061.cmake` and `docs/contracts/C061.md`. Record the path diff.

**Build.**

- [ ] In `src/cli/tune.cpp`, implement the primary path to request a calibration plan. Capture its first successful result.
- [ ] Cover the boundary where operators compare a measured candidate. Check that the device ID is preserved. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C061.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Request a calibration plan. Confirm that no settings change. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C061.cmake`. Assert that no settings change for case 1 and stale results cannot apply for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, request a calibration plan. Record absence on trunk if new and verify the completed action on head. Save `C061-01.png`. Pass when no settings change on head and prior behavior remains intact.
- [ ] Lane 2. Compare a measured candidate. Save `C061-02.png`. Pass when the device ID is preserved.
- [ ] Lane 3. Change hardware. Save `C061-03.png`. Pass when stale results cannot apply.
- [ ] Lane 4. Roll back an applied preset. Save `C061-04.png`. Pass when the previous values return.
- [ ] Lane 5. In a clean home, request a calibration plan twice. Save `C061-05.png`. Pass when no settings change on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, compare a measured candidate while a second operator runs the primary case. Save `C061-06.png`. Pass when the device ID is preserved without affecting the other result.
- [ ] Lane 7. After a process restart, change hardware. Save `C061-07.png`. Pass when stale results cannot apply with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, roll back an applied preset. Save `C061-08.png`. Pass when the previous values return without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C061-09.png`. Pass when no settings change without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, request a calibration plan using the recorded revision. Save `C061-10.png`. Pass when no settings change and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to request a calibration plan and separately to observe that no settings change.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C061/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 30000 ms for isolated work or 60000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C061/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C061/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that the previous values return. Freeze children, revert the `C061` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c062"></a>

## Persist operation plans and results (C062)

**Depends on.** C055, C058. Base `main`. Owner `C062` alone writes `cata/c062-ops`. Title `feat(cli): persist operation plans and results`.

Goal. Version operations, dry runs, cancellation and result history under the active profile. Exclude unattended configuration changes.

**Files.**

- [ ] Own only `src/cli/ops.cpp`, `src/state/runs.cpp`, `modules/C062.cmake`, `tests/C062.cmake` and `docs/contracts/C062.md`. Record the path diff.

**Build.**

- [ ] In `src/cli/ops.cpp`, implement the primary path to preview an operation. Capture its first successful result.
- [ ] Cover the boundary where operators submit twice with one ID. Check that one run exists. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C062.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Preview an operation. Confirm that no process starts. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C062.cmake`. Assert that no process starts for case 1 and history reflects interruption for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, preview an operation. Record absence on trunk if new and verify the completed action on head. Save `C062-01.png`. Pass when no process starts on head and prior behavior remains intact.
- [ ] Lane 2. Submit twice with one ID. Save `C062-02.png`. Pass when one run exists.
- [ ] Lane 3. Restart during a run. Save `C062-03.png`. Pass when history reflects interruption.
- [ ] Lane 4. Read a result. Save `C062-04.png`. Pass when secret values stay absent.
- [ ] Lane 5. In a clean home, preview an operation twice. Save `C062-05.png`. Pass when no process starts on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, submit twice with one ID while a second operator runs the primary case. Save `C062-06.png`. Pass when one run exists without affecting the other result.
- [ ] Lane 7. After a process restart, restart during a run. Save `C062-07.png`. Pass when history reflects interruption with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, read a result. Save `C062-08.png`. Pass when secret values stay absent without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C062-09.png`. Pass when no process starts without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, preview an operation using the recorded revision. Save `C062-10.png`. Pass when no process starts and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to preview an operation and separately to observe that no process starts.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C062/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 2000 ms for isolated work or 4000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C062/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C062/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that secret values stay absent. Freeze children, revert the `C062` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c063"></a>

## Run reproducible benchmark suites (C063)

**Depends on.** C054, C007, C029, C055. Base `main`. Owner `C063` alone writes `cata/c063-bench`. Title `feat(cli): run reproducible benchmark suites`.

Goal. Implement run, cancel, report and compare with frozen corpus checks and a separate quick mode. Exclude publishing scores.

**Files.**

- [ ] Own only `src/cli/bench.cpp`, `src/bench/protocol.cpp`, `modules/C063.cmake`, `tests/C063.cmake` and `docs/contracts/C063.md`. Record the path diff.

**Build.**

- [ ] In `src/cli/bench.cpp`, implement the primary path to run the quick suite. Capture its first successful result.
- [ ] Cover the boundary where operators modify the corpus. Check that standard mode refuses it. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C063.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Run the quick suite. Confirm that no standard label appears. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C063.cmake`. Assert that no standard label appears for case 1 and no partial score is ranked for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, run the quick suite. Record absence on trunk if new and verify the completed action on head. Save `C063-01.png`. Pass when no standard label appears on head and prior behavior remains intact.
- [ ] Lane 2. Modify the corpus. Save `C063-02.png`. Pass when standard mode refuses it.
- [ ] Lane 3. Cancel a tracked run. Save `C063-03.png`. Pass when no partial score is ranked.
- [ ] Lane 4. Compare different profiles. Save `C063-04.png`. Pass when the report marks them incomparable.
- [ ] Lane 5. In a clean home, run the quick suite twice. Save `C063-05.png`. Pass when no standard label appears on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, modify the corpus while a second operator runs the primary case. Save `C063-06.png`. Pass when standard mode refuses it without affecting the other result.
- [ ] Lane 7. After a process restart, cancel a tracked run. Save `C063-07.png`. Pass when no partial score is ranked with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, compare different profiles. Save `C063-08.png`. Pass when the report marks them incomparable without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C063-09.png`. Pass when no standard label appears without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, run the quick suite using the recorded revision. Save `C063-10.png`. Pass when no standard label appears and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to run the quick suite and separately to observe that no standard label appears.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C063/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 15000 ms for isolated work or 30000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C063/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C063/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that the report marks them incomparable. Freeze children, revert the `C063` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c064"></a>

## Start the Qt shell (C064)

**Depends on.** C004, C014. Base `main`. Owner `C064` alone writes `cata/c064-window`. Title `feat(desktop): start the Qt shell`.

Goal. Create a Qt6 shell with first-run setup, accessible keyboard navigation, localization and isolated settings. Exclude launching a Node sidecar.

**Files.**

- [ ] Own only `desktop/main.cpp`, `desktop/window.cpp`, `modules/C064.cmake`, `tests/C064.cmake` and `docs/contracts/C064.md`. Record the path diff.

**Build.**

- [ ] In `desktop/main.cpp`, implement the primary path to open with an empty profile. Capture its first successful result.
- [ ] Cover the boundary where operators switch to RTL. Check that labels remain readable. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C064.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Open with an empty profile. Confirm that setup appears. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C064.cmake`. Assert that setup appears for case 1 and composition commits once for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, open with an empty profile. Record absence on trunk if new and verify the completed action on head. Save `C064-01.png`. Pass when setup appears on head and prior behavior remains intact.
- [ ] Lane 2. Switch to RTL. Save `C064-02.png`. Pass when labels remain readable.
- [ ] Lane 3. Type via an IME. Save `C064-03.png`. Pass when composition commits once.
- [ ] Lane 4. Restart after closing. Save `C064-04.png`. Pass when window state returns.
- [ ] Lane 5. In a clean home, open with an empty profile twice. Save `C064-05.png`. Pass when setup appears on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, switch to RTL while a second operator runs the primary case. Save `C064-06.png`. Pass when labels remain readable without affecting the other result.
- [ ] Lane 7. After a process restart, type via an IME. Save `C064-07.png`. Pass when composition commits once with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, restart after closing. Save `C064-08.png`. Pass when window state returns without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C064-09.png`. Pass when setup appears without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, open with an empty profile using the recorded revision. Save `C064-10.png`. Pass when setup appears and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to open with an empty profile and separately to observe that setup appears.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C064/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 2000 ms for isolated work or 4000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C064/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C064/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that window state returns. Freeze children, revert the `C064` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c065"></a>

## Manage local models and transfers (C065)

**Depends on.** C064, C056, C057. Base `main`. Owner `C065` alone writes `cata/c065-library`. Title `feat(desktop): manage local models and transfers`.

Goal. Use the shared installation service for discovery, import, pause, recovery and model folder operations. Exclude maintaining a second catalog.

**Files.**

- [ ] Own only `desktop/library.cpp`, `desktop/transfers.cpp`, `modules/C065.cmake`, `tests/C065.cmake` and `docs/contracts/C065.md`. Record the path diff.

**Build.**

- [ ] In `desktop/library.cpp`, implement the primary path to open an imported pack. Capture its first successful result.
- [ ] Cover the boundary where operators pause a download. Check that progress stops in both clients. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C065.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Open an imported pack. Confirm that the CLI identity agrees. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C065.cmake`. Assert that the CLI identity agrees for case 1 and recovery is offered for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, open an imported pack. Record absence on trunk if new and verify the completed action on head. Save `C065-01.png`. Pass when the CLI identity agrees on head and prior behavior remains intact.
- [ ] Lane 2. Pause a download. Save `C065-02.png`. Pass when progress stops in both clients.
- [ ] Lane 3. Reopen mid-move. Save `C065-03.png`. Pass when recovery is offered.
- [ ] Lane 4. Cancel removal. Save `C065-04.png`. Pass when no files change.
- [ ] Lane 5. In a clean home, open an imported pack twice. Save `C065-05.png`. Pass when the CLI identity agrees on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, pause a download while a second operator runs the primary case. Save `C065-06.png`. Pass when progress stops in both clients without affecting the other result.
- [ ] Lane 7. After a process restart, reopen mid-move. Save `C065-07.png`. Pass when recovery is offered with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, cancel removal. Save `C065-08.png`. Pass when no files change without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C065-09.png`. Pass when the CLI identity agrees without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, open an imported pack using the recorded revision. Save `C065-10.png`. Pass when the CLI identity agrees and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to open an imported pack and separately to observe that the CLI identity agrees.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C065/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 3000 ms for isolated work or 6000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C065/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C065/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that no files change. Freeze children, revert the `C065` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c066"></a>

## Expose runtime diagnostics (C066)

**Depends on.** C064, C055, C061, C063. Base `main`. Owner `C066` alone writes `cata/c066-console`. Title `feat(desktop): expose runtime diagnostics`.

Goal. Bind instance controls, launch settings, telemetry, calibration and benchmark views to native services. Exclude inventing default measurements.

**Files.**

- [ ] Own only `desktop/instances.cpp`, `desktop/performance.cpp`, `modules/C066.cmake`, `tests/C066.cmake` and `docs/contracts/C066.md`. Record the path diff.

**Build.**

- [ ] In `desktop/instances.cpp`, implement the primary path to start a selected profile. Capture its first successful result.
- [ ] Cover the boundary where operators stop a secondary instance. Check that the primary stays ready. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C066.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Start a selected profile. Confirm that the active device appears. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C066.cmake`. Assert that the active device appears for case 1 and keys are absent for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, start a selected profile. Record absence on trunk if new and verify the completed action on head. Save `C066-01.png`. Pass when the active device appears on head and prior behavior remains intact.
- [ ] Lane 2. Stop a secondary instance. Save `C066-02.png`. Pass when the primary stays ready.
- [ ] Lane 3. Export diagnostics. Save `C066-03.png`. Pass when keys are absent.
- [ ] Lane 4. Switch benchmark tracks. Save `C066-04.png`. Pass when labels and units match the report.
- [ ] Lane 5. In a clean home, start a selected profile twice. Save `C066-05.png`. Pass when the active device appears on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, stop a secondary instance while a second operator runs the primary case. Save `C066-06.png`. Pass when the primary stays ready without affecting the other result.
- [ ] Lane 7. After a process restart, export diagnostics. Save `C066-07.png`. Pass when keys are absent with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, switch benchmark tracks. Save `C066-08.png`. Pass when labels and units match the report without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C066-09.png`. Pass when the active device appears without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, start a selected profile using the recorded revision. Save `C066-10.png`. Pass when the active device appears and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to start a selected profile and separately to observe that the active device appears.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C066/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 5000 ms for isolated work or 10000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C066/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C066/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that labels and units match the report. Freeze children, revert the `C066` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c067"></a>

## Stream chat from Qt (C067)

**Depends on.** C064, C044. Base `main`. Owner `C067` alone writes `cata/c067-dialog`. Title `feat(desktop): stream chat from Qt`.

Goal. Send multi-turn messages asynchronously and commit complete responses with explicit cancel and retry states. Exclude saving interrupted drafts to history.

**Files.**

- [ ] Own only `desktop/chat.cpp`, `desktop/composer.cpp`, `modules/C067.cmake`, `tests/C067.cmake` and `docs/contracts/C067.md`. Record the path diff.

**Build.**

- [ ] In `desktop/chat.cpp`, implement the primary path to send a multilingual turn. Capture its first successful result.
- [ ] Cover the boundary where operators cancel mid-stream. Check that the composer reopens. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C067.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Send a multilingual turn. Confirm that the rendered answer matches API text. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C067.cmake`. Assert that the rendered answer matches API text for case 1 and one assistant turn appears for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, send a multilingual turn. Record absence on trunk if new and verify the completed action on head. Save `C067-01.png`. Pass when the rendered answer matches API text on head and prior behavior remains intact.
- [ ] Lane 2. Cancel mid-stream. Save `C067-02.png`. Pass when the composer reopens.
- [ ] Lane 3. Retry a failure. Save `C067-03.png`. Pass when one assistant turn appears.
- [ ] Lane 4. Clear the view. Save `C067-04.png`. Pass when no pending reply repopulates it.
- [ ] Lane 5. In a clean home, send a multilingual turn twice. Save `C067-05.png`. Pass when the rendered answer matches API text on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, cancel mid-stream while a second operator runs the primary case. Save `C067-06.png`. Pass when the composer reopens without affecting the other result.
- [ ] Lane 7. After a process restart, retry a failure. Save `C067-07.png`. Pass when one assistant turn appears with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, clear the view. Save `C067-08.png`. Pass when no pending reply repopulates it without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C067-09.png`. Pass when the rendered answer matches API text without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, send a multilingual turn using the recorded revision. Save `C067-10.png`. Pass when the rendered answer matches API text and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to send a multilingual turn and separately to observe that the rendered answer matches API text.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C067/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 5000 ms for isolated work or 10000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C067/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C067/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that no pending reply repopulates it. Freeze children, revert the `C067` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c068"></a>

## Persist workspaces and sessions (C068)

**Depends on.** C067. Base `main`. Owner `C068` alone writes `cata/c068-history`. Title `feat(desktop): persist workspaces and sessions`.

Goal. Store atomic conversation revisions with forks, compaction, reattachment and recovery. Exclude uploading conversations.

**Files.**

- [ ] Own only `desktop/workspace.cpp`, `src/state/sessions.cpp`, `modules/C068.cmake`, `tests/C068.cmake` and `docs/contracts/C068.md`. Record the path diff.

**Build.**

- [ ] In `desktop/workspace.cpp`, implement the primary path to fork a thread. Capture its first successful result.
- [ ] Cover the boundary where operators restart during a turn. Check that one active request reattaches or reports interruption. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C068.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Fork a thread. Confirm that the parent stays unchanged. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C068.cmake`. Assert that the parent stays unchanged for case 1 and pinned turns survive for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, fork a thread. Record absence on trunk if new and verify the completed action on head. Save `C068-01.png`. Pass when the parent stays unchanged on head and prior behavior remains intact.
- [ ] Lane 2. Restart during a turn. Save `C068-02.png`. Pass when one active request reattaches or reports interruption.
- [ ] Lane 3. Compact a long history. Save `C068-03.png`. Pass when pinned turns survive.
- [ ] Lane 4. Change workspace. Save `C068-04.png`. Pass when private turns do not leak.
- [ ] Lane 5. In a clean home, fork a thread twice. Save `C068-05.png`. Pass when the parent stays unchanged on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, restart during a turn while a second operator runs the primary case. Save `C068-06.png`. Pass when one active request reattaches or reports interruption without affecting the other result.
- [ ] Lane 7. After a process restart, compact a long history. Save `C068-07.png`. Pass when pinned turns survive with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, change workspace. Save `C068-08.png`. Pass when private turns do not leak without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C068-09.png`. Pass when the parent stays unchanged without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, fork a thread using the recorded revision. Save `C068-10.png`. Pass when the parent stays unchanged and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to fork a thread and separately to observe that the parent stays unchanged.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C068/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 2000 ms for isolated work or 4000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C068/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C068/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that private turns do not leak. Freeze children, revert the `C068` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c069"></a>

## Configure remote providers (C069)

**Depends on.** C067, C058, C047, C048. Base `main`. Owner `C069` alone writes `cata/c069-providers`. Title `feat(desktop): configure remote providers`.

Goal. Discover opt-in remote models with TLS, redacted credential references and provider-specific reasoning controls. Exclude automatic submission of local prompts.

**Files.**

- [ ] Own only `desktop/providers.cpp`, `src/http/provider.cpp`, `modules/C069.cmake`, `tests/C069.cmake` and `docs/contracts/C069.md`. Record the path diff.

**Build.**

- [ ] In `desktop/providers.cpp`, implement the primary path to add a local HTTPS fixture. Capture its first successful result.
- [ ] Cover the boundary where operators invalidate its certificate. Check that no prompt leaves. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C069.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Add a local HTTPS fixture. Confirm that its models appear. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C069.cmake`. Assert that its models appear for case 1 and the credential reference disappears for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, add a local HTTPS fixture. Record absence on trunk if new and verify the completed action on head. Save `C069-01.png`. Pass when its models appear on head and prior behavior remains intact.
- [ ] Lane 2. Invalidate its certificate. Save `C069-02.png`. Pass when no prompt leaves.
- [ ] Lane 3. Remove the provider. Save `C069-03.png`. Pass when the credential reference disappears.
- [ ] Lane 4. Switch reasoning mode. Save `C069-04.png`. Pass when the captured request matches.
- [ ] Lane 5. In a clean home, add a local HTTPS fixture twice. Save `C069-05.png`. Pass when its models appear on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, invalidate its certificate while a second operator runs the primary case. Save `C069-06.png`. Pass when no prompt leaves without affecting the other result.
- [ ] Lane 7. After a process restart, remove the provider. Save `C069-07.png`. Pass when the credential reference disappears with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, switch reasoning mode. Save `C069-08.png`. Pass when the captured request matches without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C069-09.png`. Pass when its models appear without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, add a local HTTPS fixture using the recorded revision. Save `C069-10.png`. Pass when its models appear and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to add a local HTTPS fixture and separately to observe that its models appear.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C069/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 2000 ms for isolated work or 4000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C069/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C069/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that the captured request matches. Freeze children, revert the `C069` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c070"></a>

## Authorize local tool actions (C070)

**Depends on.** C068, C050. Base `main`. Owner `C070` alone writes `cata/c070-agent`. Title `feat(agent): authorize local tool actions`.

Goal. Separate plan, manual and automatic action policies by workspace and show pending tool effects. Exclude implicit permission escalation.

**Files.**

- [ ] Own only `src/agent/permissions.cpp`, `desktop/approvals.cpp`, `modules/C070.cmake`, `tests/C070.cmake` and `docs/contracts/C070.md`. Record the path diff.

**Build.**

- [ ] In `src/agent/permissions.cpp`, implement the primary path to request a write in plan mode. Capture its first successful result.
- [ ] Cover the boundary where operators deny a manual tool. Check that the action stays blocked. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C070.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Request a write in plan mode. Confirm that no file changes. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C070.cmake`. Assert that no file changes for case 1 and only that operation runs for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, request a write in plan mode. Record absence on trunk if new and verify the completed action on head. Save `C070-01.png`. Pass when no file changes on head and prior behavior remains intact.
- [ ] Lane 2. Deny a manual tool. Save `C070-02.png`. Pass when the action stays blocked.
- [ ] Lane 3. Allow one operation. Save `C070-03.png`. Pass when only that operation runs.
- [ ] Lane 4. Switch workspace. Save `C070-04.png`. Pass when old approval is invalid.
- [ ] Lane 5. In a clean home, request a write in plan mode twice. Save `C070-05.png`. Pass when no file changes on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, deny a manual tool while a second operator runs the primary case. Save `C070-06.png`. Pass when the action stays blocked without affecting the other result.
- [ ] Lane 7. After a process restart, allow one operation. Save `C070-07.png`. Pass when only that operation runs with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, switch workspace. Save `C070-08.png`. Pass when old approval is invalid without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C070-09.png`. Pass when no file changes without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, request a write in plan mode using the recorded revision. Save `C070-10.png`. Pass when no file changes and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to request a write in plan mode and separately to observe that no file changes.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C070/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 1500 ms for isolated work or 3000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C070/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C070/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that old approval is invalid. Freeze children, revert the `C070` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c071"></a>

## Track tasks and subagents (C071)

**Depends on.** C070. Base `main`. Owner `C071` alone writes `cata/c071-tasks`. Title `feat(agent): track tasks and subagents`.

Goal. Bind skills, custom commands and cancellable child tasks to a scoped session ledger. Exclude granting children broader permissions.

**Files.**

- [ ] Own only `src/agent/tasks.cpp`, `desktop/tasks.cpp`, `modules/C071.cmake`, `tests/C071.cmake` and `docs/contracts/C071.md`. Record the path diff.

**Build.**

- [ ] In `src/agent/tasks.cpp`, implement the primary path to select a skill. Capture its first successful result.
- [ ] Cover the boundary where operators cancel a parent. Check that children stop. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C071.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Select a skill. Confirm that the active name appears. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C071.cmake`. Assert that the active name appears for case 1 and completed steps are not replayed for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, select a skill. Record absence on trunk if new and verify the completed action on head. Save `C071-01.png`. Pass when the active name appears on head and prior behavior remains intact.
- [ ] Lane 2. Cancel a parent. Save `C071-02.png`. Pass when children stop.
- [ ] Lane 3. Reopen a task. Save `C071-03.png`. Pass when completed steps are not replayed.
- [ ] Lane 4. Request a forbidden child action. Save `C071-04.png`. Pass when the parent policy holds.
- [ ] Lane 5. In a clean home, select a skill twice. Save `C071-05.png`. Pass when the active name appears on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, cancel a parent while a second operator runs the primary case. Save `C071-06.png`. Pass when children stop without affecting the other result.
- [ ] Lane 7. After a process restart, reopen a task. Save `C071-07.png`. Pass when completed steps are not replayed with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, request a forbidden child action. Save `C071-08.png`. Pass when the parent policy holds without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C071-09.png`. Pass when the active name appears without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, select a skill using the recorded revision. Save `C071-10.png`. Pass when the active name appears and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to select a skill and separately to observe that the active name appears.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C071/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 3000 ms for isolated work or 6000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C071/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C071/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that the parent policy holds. Freeze children, revert the `C071` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c072"></a>

## Isolate media and artifact previews (C072)

**Depends on.** C068, C052, C053. Base `main`. Owner `C072` alone writes `cata/c072-art`. Title `feat(desktop): isolate media and artifact previews`.

Goal. Preview generated images and allowed files inside a constrained renderer and attach selected media to turns. Exclude running active content from artifacts.

**Files.**

- [ ] Own only `desktop/preview.cpp`, `desktop/attachments.cpp`, `modules/C072.cmake`, `tests/C072.cmake` and `docs/contracts/C072.md`. Record the path diff.

**Build.**

- [ ] In `desktop/preview.cpp`, implement the primary path to attach a picture. Capture its first successful result.
- [ ] Cover the boundary where operators open a generated image. Check that the displayed dimensions match. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C072.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Attach a picture. Confirm that the model receives its role. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C072.cmake`. Assert that the model receives its role for case 1 and no network request fires for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, attach a picture. Record absence on trunk if new and verify the completed action on head. Save `C072-01.png`. Pass when the model receives its role on head and prior behavior remains intact.
- [ ] Lane 2. Open a generated image. Save `C072-02.png`. Pass when the displayed dimensions match.
- [ ] Lane 3. Preview active SVG. Save `C072-03.png`. Pass when no network request fires.
- [ ] Lane 4. Remove an attachment. Save `C072-04.png`. Pass when the outgoing request excludes it.
- [ ] Lane 5. In a clean home, attach a picture twice. Save `C072-05.png`. Pass when the model receives its role on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, open a generated image while a second operator runs the primary case. Save `C072-06.png`. Pass when the displayed dimensions match without affecting the other result.
- [ ] Lane 7. After a process restart, preview active SVG. Save `C072-07.png`. Pass when no network request fires with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, remove an attachment. Save `C072-08.png`. Pass when the outgoing request excludes it without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C072-09.png`. Pass when the model receives its role without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, attach a picture using the recorded revision. Save `C072-10.png`. Pass when the model receives its role and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to attach a picture and separately to observe that the model receives its role.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C072/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 3000 ms for isolated work or 6000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C072/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C072/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that the outgoing request excludes it. Freeze children, revert the `C072` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c073"></a>

## Scope memory and search tools (C073)

**Depends on.** C070. Base `main`. Owner `C073` alone writes `cata/c073-search`. Title `feat(desktop): scope memory and search tools`.

Goal. Limit workspace search and memory to the selected scope and require consent for external search and browser actions. Exclude automatic remote indexing.

**Files.**

- [ ] Own only `desktop/search.cpp`, `src/agent/context.cpp`, `modules/C073.cmake`, `tests/C073.cmake` and `docs/contracts/C073.md`. Record the path diff.

**Build.**

- [ ] In `desktop/search.cpp`, implement the primary path to search an indexed document. Capture its first successful result.
- [ ] Cover the boundary where operators switch workspaces. Check that old results vanish. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C073.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Search an indexed document. Confirm that the intended excerpt appears. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C073.cmake`. Assert that the intended excerpt appears for case 1 and no outbound request occurs for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, search an indexed document. Record absence on trunk if new and verify the completed action on head. Save `C073-01.png`. Pass when the intended excerpt appears on head and prior behavior remains intact.
- [ ] Lane 2. Switch workspaces. Save `C073-02.png`. Pass when old results vanish.
- [ ] Lane 3. Deny external search. Save `C073-03.png`. Pass when no outbound request occurs.
- [ ] Lane 4. Close a browser session. Save `C073-04.png`. Pass when its handles expire.
- [ ] Lane 5. In a clean home, search an indexed document twice. Save `C073-05.png`. Pass when the intended excerpt appears on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, switch workspaces while a second operator runs the primary case. Save `C073-06.png`. Pass when old results vanish without affecting the other result.
- [ ] Lane 7. After a process restart, deny external search. Save `C073-07.png`. Pass when no outbound request occurs with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, close a browser session. Save `C073-08.png`. Pass when its handles expire without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C073-09.png`. Pass when the intended excerpt appears without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, search an indexed document using the recorded revision. Save `C073-10.png`. Pass when the intended excerpt appears and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to search an indexed document and separately to observe that the intended excerpt appears.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C073/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 3000 ms for isolated work or 6000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C073/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C073/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that its handles expire. Freeze children, revert the `C073` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c074"></a>

## Transcribe opted-in speech (C074)

**Depends on.** C067. Base `main`. Owner `C074` alone writes `cata/c074-voice`. Title `feat(desktop): transcribe opted-in speech`.

Goal. Capture consented input and show an editable transcript before sending. Exclude background recording.

**Files.**

- [ ] Own only `desktop/dictation.cpp`, `src/media/audio.cpp`, `modules/C074.cmake`, `tests/C074.cmake` and `docs/contracts/C074.md`. Record the path diff.

**Build.**

- [ ] In `desktop/dictation.cpp`, implement the primary path to deny microphone permission. Capture its first successful result.
- [ ] Cover the boundary where operators feed the licensed speech fixture. Check that the expected text appears. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C074.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Deny microphone permission. Confirm that the composer remains usable. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C074.cmake`. Assert that the composer remains usable for case 1 and the device is released for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, deny microphone permission. Record absence on trunk if new and verify the completed action on head. Save `C074-01.png`. Pass when the composer remains usable on head and prior behavior remains intact.
- [ ] Lane 2. Feed the licensed speech fixture. Save `C074-02.png`. Pass when the expected text appears.
- [ ] Lane 3. Stop capture. Save `C074-03.png`. Pass when the device is released.
- [ ] Lane 4. Discard the draft. Save `C074-04.png`. Pass when nothing is sent.
- [ ] Lane 5. In a clean home, deny microphone permission twice. Save `C074-05.png`. Pass when the composer remains usable on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, feed the licensed speech fixture while a second operator runs the primary case. Save `C074-06.png`. Pass when the expected text appears without affecting the other result.
- [ ] Lane 7. After a process restart, stop capture. Save `C074-07.png`. Pass when the device is released with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, discard the draft. Save `C074-08.png`. Pass when nothing is sent without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C074-09.png`. Pass when the composer remains usable without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, deny microphone permission using the recorded revision. Save `C074-10.png`. Pass when the composer remains usable and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to deny microphone permission and separately to observe that the composer remains usable.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C074/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 10000 ms for isolated work or 20000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C074/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C074/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that nothing is sent. Freeze children, revert the `C074` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c075"></a>

## Serve browser chat and monitoring (C075)

**Depends on.** C044, C041, C045, C050. Base `main`. Owner `C075` alone writes `cata/c075-web`. Title `feat(web): serve browser chat and monitoring`.

Goal. Serve local browser chat and API monitoring from packaged static resources with no Node runtime. Exclude desktop webview embedding.

**Files.**

- [ ] Own only `src/http/web.cpp`, `resources/web/index.html`, `resources/web/client.js`, `modules/C075.cmake`, `tests/C075.cmake` and `docs/contracts/C075.md`. Record the path diff.

**Build.**

- [ ] In `src/http/web.cpp`, implement the primary path to open local chat. Capture its first successful result.
- [ ] Cover the boundary where operators stream a response. Check that the final text matches. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C075.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Open local chat. Confirm that the served model appears. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C075.cmake`. Assert that the served model appears for case 1 and counts reflect the turn for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, open local chat. Record absence on trunk if new and verify the completed action on head. Save `C075-01.png`. Pass when the served model appears on head and prior behavior remains intact.
- [ ] Lane 2. Stream a response. Save `C075-02.png`. Pass when the final text matches.
- [ ] Lane 3. Inspect the monitor. Save `C075-03.png`. Pass when counts reflect the turn.
- [ ] Lane 4. Disconnect the browser. Save `C075-04.png`. Pass when worker ownership clears.
- [ ] Lane 5. In a clean home, open local chat twice. Save `C075-05.png`. Pass when the served model appears on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, stream a response while a second operator runs the primary case. Save `C075-06.png`. Pass when the final text matches without affecting the other result.
- [ ] Lane 7. After a process restart, inspect the monitor. Save `C075-07.png`. Pass when counts reflect the turn with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, disconnect the browser. Save `C075-08.png`. Pass when worker ownership clears without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C075-09.png`. Pass when the served model appears without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, open local chat using the recorded revision. Save `C075-10.png`. Pass when the served model appears and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to open local chat and separately to observe that the served model appears.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C075/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 5000 ms for isolated work or 10000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C075/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C075/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that worker ownership clears. Freeze children, revert the `C075` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c076"></a>

## Constrain shared sessions (C076)

**Depends on.** C075, C069, C049. Base `main`. Owner `C076` alone writes `cata/c076-share`. Title `feat(network): constrain shared sessions`.

Goal. Expose opt-in share and tunnel sessions with scoped keys, origin controls and revocation. Exclude sharing local management or tools.

**Files.**

- [ ] Own only `src/http/share.cpp`, `desktop/share.cpp`, `modules/C076.cmake`, `tests/C076.cmake` and `docs/contracts/C076.md`. Record the path diff.

**Build.**

- [ ] In `src/http/share.cpp`, implement the primary path to enable a test share. Capture its first successful result.
- [ ] Cover the boundary where operators request MCP remotely. Check that access is denied. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C076.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Enable a test share. Confirm that only approved routes appear. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C076.cmake`. Assert that only approved routes appear for case 1 and the next request fails for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, enable a test share. Record absence on trunk if new and verify the completed action on head. Save `C076-01.png`. Pass when only approved routes appear on head and prior behavior remains intact.
- [ ] Lane 2. Request MCP remotely. Save `C076-02.png`. Pass when access is denied.
- [ ] Lane 3. Revoke the link. Save `C076-03.png`. Pass when the next request fails.
- [ ] Lane 4. Restart offline. Save `C076-04.png`. Pass when the public listener stays closed.
- [ ] Lane 5. In a clean home, enable a test share twice. Save `C076-05.png`. Pass when only approved routes appear on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, request MCP remotely while a second operator runs the primary case. Save `C076-06.png`. Pass when access is denied without affecting the other result.
- [ ] Lane 7. After a process restart, revoke the link. Save `C076-07.png`. Pass when the next request fails with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, restart offline. Save `C076-08.png`. Pass when the public listener stays closed without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C076-09.png`. Pass when only approved routes appear without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, enable a test share using the recorded revision. Save `C076-10.png`. Pass when only approved routes appear and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to enable a test share and separately to observe that only approved routes appear.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C076/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 3000 ms for isolated work or 6000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C076/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C076/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that the public listener stays closed. Freeze children, revert the `C076` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c077"></a>

## Verify component revisions independently (C077)

**Depends on.** C065, C002. Base `main`. Owner `C077` alone writes `cata/c077-update`. Title `feat(update): verify component revisions independently`.

Goal. Check signed engine, control and app releases through established libraries and switch atomically with rollback. Exclude publishing or signing public releases.

**Files.**

- [ ] Own only `src/update/manifest.cpp`, `desktop/updates.cpp`, `modules/C077.cmake`, `tests/C077.cmake` and `docs/contracts/C077.md`. Record the path diff.

**Build.**

- [ ] In `src/update/manifest.cpp`, implement the primary path to choose a local release fixture. Capture its first successful result.
- [ ] Cover the boundary where operators corrupt a manifest. Check that activation fails. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C077.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Choose a local release fixture. Confirm that its version appears. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C077.cmake`. Assert that its version appears for case 1 and resume retains the old app for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, choose a local release fixture. Record absence on trunk if new and verify the completed action on head. Save `C077-01.png`. Pass when its version appears on head and prior behavior remains intact.
- [ ] Lane 2. Corrupt a manifest. Save `C077-02.png`. Pass when activation fails.
- [ ] Lane 3. Interrupt a download. Save `C077-03.png`. Pass when resume retains the old app.
- [ ] Lane 4. Roll back an engine. Save `C077-04.png`. Pass when the previous version starts.
- [ ] Lane 5. In a clean home, choose a local release fixture twice. Save `C077-05.png`. Pass when its version appears on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, corrupt a manifest while a second operator runs the primary case. Save `C077-06.png`. Pass when activation fails without affecting the other result.
- [ ] Lane 7. After a process restart, interrupt a download. Save `C077-07.png`. Pass when resume retains the old app with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, roll back an engine. Save `C077-08.png`. Pass when the previous version starts without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C077-09.png`. Pass when its version appears without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, choose a local release fixture using the recorded revision. Save `C077-10.png`. Pass when its version appears and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to choose a local release fixture and separately to observe that its version appears.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C077/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 8000 ms for isolated work or 16000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C077/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C077/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that the previous version starts. Freeze children, revert the `C077` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c078"></a>

## Stage an isolated Linux package (C078)

**Depends on.** C006, C077, C066. Base `main`. Owner `C078` alone writes `cata/c078-linux`. Title `build(linux): stage an isolated Linux package`.

Goal. Stage an AppImage and CLI archive with desktop integration, Qt plugins and component notices. Exclude system-wide installation.

**Files.**

- [ ] Own only `packaging/linux.cmake`, `packaging/cata.desktop`, `modules/C078.cmake`, `tests/C078.cmake` and `docs/contracts/C078.md`. Record the path diff.

**Build.**

- [ ] In `packaging/linux.cmake`, implement the primary path to launch on a clean Linux VM. Capture its first successful result.
- [ ] Cover the boundary where operators run the CLI outside the tree. Check that help succeeds. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C078.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Launch on a clean Linux VM. Confirm that the first-run window opens. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C078.cmake`. Assert that the first-run window opens for case 1 and settings survive for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, launch on a clean Linux VM. Record absence on trunk if new and verify the completed action on head. Save `C078-01.png`. Pass when the first-run window opens on head and prior behavior remains intact.
- [ ] Lane 2. Run the CLI outside the tree. Save `C078-02.png`. Pass when help succeeds.
- [ ] Lane 3. Upgrade the fixture. Save `C078-03.png`. Pass when settings survive.
- [ ] Lane 4. Uninstall in the VM. Save `C078-04.png`. Pass when external models remain.
- [ ] Lane 5. In a clean home, launch on a clean Linux VM twice. Save `C078-05.png`. Pass when the first-run window opens on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, run the CLI outside the tree while a second operator runs the primary case. Save `C078-06.png`. Pass when help succeeds without affecting the other result.
- [ ] Lane 7. After a process restart, upgrade the fixture. Save `C078-07.png`. Pass when settings survive with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, uninstall in the VM. Save `C078-08.png`. Pass when external models remain without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C078-09.png`. Pass when the first-run window opens without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, launch on a clean Linux VM using the recorded revision. Save `C078-10.png`. Pass when the first-run window opens and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to launch on a clean Linux VM and separately to observe that the first-run window opens.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C078/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 120000 ms for isolated work or 240000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C078/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C078/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that external models remain. Freeze children, revert the `C078` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c079"></a>

## Stage the per-user installer (C079)

**Depends on.** C006, C077, C066. Base `main`. Owner `C079` alone writes `cata/c079-win`. Title `build(windows): stage the per-user installer`.

Goal. Stage a Windows installer with runtime inventory, repair diagnostics and explicit data retention. Exclude requiring administrator credentials by default.

**Files.**

- [ ] Own only `packaging/windows.nsi`, `packaging/windows.cmake`, `modules/C079.cmake`, `tests/C079.cmake` and `docs/contracts/C079.md`. Record the path diff.

**Build.**

- [ ] In `packaging/windows.nsi`, implement the primary path to install in a standard account. Capture its first successful result.
- [ ] Cover the boundary where operators use a Unicode path. Check that chat loads. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C079.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Install in a standard account. Confirm that the launcher opens. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C079.cmake`. Assert that the launcher opens for case 1 and repair instructions appear for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, install in a standard account. Record absence on trunk if new and verify the completed action on head. Save `C079-01.png`. Pass when the launcher opens on head and prior behavior remains intact.
- [ ] Lane 2. Use a Unicode path. Save `C079-02.png`. Pass when chat loads.
- [ ] Lane 3. Simulate an access lock. Save `C079-03.png`. Pass when repair instructions appear.
- [ ] Lane 4. Uninstall keeping data. Save `C079-04.png`. Pass when the test profile remains.
- [ ] Lane 5. In a clean home, install in a standard account twice. Save `C079-05.png`. Pass when the launcher opens on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, use a Unicode path while a second operator runs the primary case. Save `C079-06.png`. Pass when chat loads without affecting the other result.
- [ ] Lane 7. After a process restart, simulate an access lock. Save `C079-07.png`. Pass when repair instructions appear with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, uninstall keeping data. Save `C079-08.png`. Pass when the test profile remains without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C079-09.png`. Pass when the launcher opens without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, install in a standard account using the recorded revision. Save `C079-10.png`. Pass when the launcher opens and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to install in a standard account and separately to observe that the launcher opens.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C079/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 180000 ms for isolated work or 360000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C079/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C079/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that the test profile remains. Freeze children, revert the `C079` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c080"></a>

## Stage the native application bundle (C080)

**Depends on.** C006, C077, C023, C066. Base `main`. Owner `C080` alone writes `cata/c080-mac`. Title `build(macos): stage the native application bundle`.

Goal. Stage an Apple Silicon app with Metal resources, Qt deployment and local signature validation. Exclude notarizing or publishing.

**Files.**

- [ ] Own only `packaging/macos.cmake`, `packaging/Info.plist`, `modules/C080.cmake`, `tests/C080.cmake` and `docs/contracts/C080.md`. Record the path diff.

**Build.**

- [ ] In `packaging/macos.cmake`, implement the primary path to open the staged app. Capture its first successful result.
- [ ] Cover the boundary where operators move the bundle. Check that relative resources resolve. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C080.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Open the staged app. Confirm that the Metal device appears. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C080.cmake`. Assert that the Metal device appears for case 1 and validation fails for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, open the staged app. Record absence on trunk if new and verify the completed action on head. Save `C080-01.png`. Pass when the Metal device appears on head and prior behavior remains intact.
- [ ] Lane 2. Move the bundle. Save `C080-02.png`. Pass when relative resources resolve.
- [ ] Lane 3. Alter a sealed asset. Save `C080-03.png`. Pass when validation fails.
- [ ] Lane 4. Remove the app. Save `C080-04.png`. Pass when personal data remains.
- [ ] Lane 5. In a clean home, open the staged app twice. Save `C080-05.png`. Pass when the Metal device appears on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, move the bundle while a second operator runs the primary case. Save `C080-06.png`. Pass when relative resources resolve without affecting the other result.
- [ ] Lane 7. After a process restart, alter a sealed asset. Save `C080-07.png`. Pass when validation fails with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, remove the app. Save `C080-08.png`. Pass when personal data remains without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C080-09.png`. Pass when the Metal device appears without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, open the staged app using the recorded revision. Save `C080-10.png`. Pass when the Metal device appears and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to open the staged app and separately to observe that the Metal device appears.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C080/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 180000 ms for isolated work or 360000 ms end to end. Without parity apply only absolute limits.

**Review gate.** The operator reviews before automatic merge.

- [ ] Copy lane 1 and 2 screenshots into `review/C080/` in the private evidence store.
- [ ] Record a 30 to 60 second video at `review/C080/flow.mp4` showing both outcomes. Post sanitized media in chat and wait for operator approval tied to the reviewed patch.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that personal data remains. Freeze children, revert the `C080` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c081"></a>

## Enforce per-family capability claims (C081)

**Depends on.** C021, C022, C023, C030, C051, C052, C053. Base `main`. Owner `C081` alone writes `cata/c081-matrix`. Title `test(devices): enforce per-family capability claims`.

Goal. Run each claimed OS, backend, quantization and feature tuple on matching hardware with scoped support diagnostics. Exclude promoting untested cells.

**Files.**

- [ ] Own only `tests/devices/matrix.json`, `tools/devices.cpp`, `modules/C081.cmake`, `tests/C081.cmake` and `docs/contracts/C081.md`. Record the path diff.

**Build.**

- [ ] In `tests/devices/matrix.json`, implement the primary path to exercise a supported tuple. Capture its first successful result.
- [ ] Cover the boundary where operators remove a runner. Check that the claim stays blocked. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C081.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Exercise a supported tuple. Confirm that real inference produces the golden output. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C081.cmake`. Assert that real inference produces the golden output for case 1 and the documented refusal appears for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, exercise a supported tuple. Record absence on trunk if new and verify the completed action on head. Save `C081-01.png`. Pass when real inference produces the golden output on head and prior behavior remains intact.
- [ ] Lane 2. Remove a runner. Save `C081-02.png`. Pass when the claim stays blocked.
- [ ] Lane 3. Select an excluded tuple. Save `C081-03.png`. Pass when the documented refusal appears.
- [ ] Lane 4. Swap quantizations. Save `C081-04.png`. Pass when evidence cannot transfer.
- [ ] Lane 5. In a clean home, exercise a supported tuple twice. Save `C081-05.png`. Pass when real inference produces the golden output on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, remove a runner while a second operator runs the primary case. Save `C081-06.png`. Pass when the claim stays blocked without affecting the other result.
- [ ] Lane 7. After a process restart, select an excluded tuple. Save `C081-07.png`. Pass when the documented refusal appears with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, swap quantizations. Save `C081-08.png`. Pass when evidence cannot transfer without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C081-09.png`. Pass when real inference produces the golden output without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, exercise a supported tuple using the recorded revision. Save `C081-10.png`. Pass when real inference produces the golden output and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to exercise a supported tuple and separately to observe that real inference produces the golden output.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C081/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 180000 ms for isolated work or 360000 ms end to end. Without parity apply only absolute limits.

**Review gate.** None. C081 is not review-gated.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that evidence cannot transfer. Freeze children, revert the `C081` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c082"></a>

## Compare equivalent production workloads (C082)

**Depends on.** C007, C063, C081, C047, C048. Base `main`. Owner `C082` alone writes `cata/c082-compare`. Title `perf(report): compare equivalent production workloads`.

Goal. Run matched HTTP, CLI, startup, loading and saturated service tracks and export distributions with work receipts. Exclude claiming gains from smaller workloads.

**Files.**

- [ ] Own only `tools/perf/compare.cpp`, `benchmarks/workloads.json`, `modules/C082.cmake`, `tests/C082.cmake` and `docs/contracts/C082.md`. Record the path diff.

**Build.**

- [ ] In `tools/perf/compare.cpp`, implement the primary path to compare one matched pair. Capture its first successful result.
- [ ] Cover the boundary where operators drop an output token. Check that the run fails. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C082.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Compare one matched pair. Confirm that both sides show identical work. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C082.cmake`. Assert that both sides show identical work for case 1 and the ratio is refused for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, compare one matched pair. Record absence on trunk if new and verify the completed action on head. Save `C082-01.png`. Pass when both sides show identical work on head and prior behavior remains intact.
- [ ] Lane 2. Drop an output token. Save `C082-02.png`. Pass when the run fails.
- [ ] Lane 3. Mix warm and cold traces. Save `C082-03.png`. Pass when the ratio is refused.
- [ ] Lane 4. Starve the generator. Save `C082-04.png`. Pass when the decision becomes inconclusive.
- [ ] Lane 5. In a clean home, compare one matched pair twice. Save `C082-05.png`. Pass when both sides show identical work on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, drop an output token while a second operator runs the primary case. Save `C082-06.png`. Pass when the run fails without affecting the other result.
- [ ] Lane 7. After a process restart, mix warm and cold traces. Save `C082-07.png`. Pass when the ratio is refused with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, starve the generator. Save `C082-08.png`. Pass when the decision becomes inconclusive without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C082-09.png`. Pass when both sides show identical work without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, compare one matched pair using the recorded revision. Save `C082-10.png`. Pass when both sides show identical work and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to compare one matched pair and separately to observe that both sides show identical work.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C082/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 30000 ms for isolated work or 60000 ms end to end. Without parity apply only absolute limits.

**Review gate.** None. C082 is not review-gated.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that the decision becomes inconclusive. Freeze children, revert the `C082` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c083"></a>

## Close the upstream behavior ledger (C083)

**Depends on.** C060, C062, C071, C072, C073, C074, C076, C078, C079, C080, C082. Base `main`. Owner `C083` alone writes `cata/c083-parity`. Title `test(parity): close the upstream behavior ledger`.

Goal. Require a passing differential receipt for every pinned workflow and supported device cell on the integrated revision. Exclude treating missing coverage as a waiver.

**Files.**

- [ ] Own only `tests/parity/ledger.json`, `tools/parity.cpp`, `modules/C083.cmake`, `tests/C083.cmake` and `docs/contracts/C083.md`. Record the path diff.

**Build.**

- [ ] In `tests/parity/ledger.json`, implement the primary path to replay a shipped workflow. Capture its first successful result.
- [ ] Cover the boundary where operators remove one mapping. Check that the release gate fails. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C083.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Replay a shipped workflow. Confirm that both outcomes agree. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C083.cmake`. Assert that both outcomes agree for case 1 and the comparison fails for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, replay a shipped workflow. Record absence on trunk if new and verify the completed action on head. Save `C083-01.png`. Pass when both outcomes agree on head and prior behavior remains intact.
- [ ] Lane 2. Remove one mapping. Save `C083-02.png`. Pass when the release gate fails.
- [ ] Lane 3. Alter a recorded exit code. Save `C083-03.png`. Pass when the comparison fails.
- [ ] Lane 4. Submit evidence for a stale build. Save `C083-04.png`. Pass when the ledger rejects it.
- [ ] Lane 5. In a clean home, replay a shipped workflow twice. Save `C083-05.png`. Pass when both outcomes agree on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, remove one mapping while a second operator runs the primary case. Save `C083-06.png`. Pass when the release gate fails without affecting the other result.
- [ ] Lane 7. After a process restart, alter a recorded exit code. Save `C083-07.png`. Pass when the comparison fails with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, submit evidence for a stale build. Save `C083-08.png`. Pass when the ledger rejects it without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C083-09.png`. Pass when both outcomes agree without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, replay a shipped workflow using the recorded revision. Save `C083-10.png`. Pass when both outcomes agree and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to replay a shipped workflow and separately to observe that both outcomes agree.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C083/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 120000 ms for isolated work or 240000 ms end to end. Without parity apply only absolute limits.

**Review gate.** None. C083 is not review-gated.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that the ledger rejects it. Freeze children, revert the `C083` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c084"></a>

## Exclude legacy runtime dependencies (C084)

**Depends on.** C083. Base `main`. Owner `C084` alone writes `cata/c084-clean`. Title `build(runtime): exclude legacy runtime dependencies`.

Goal. Remove legacy launch paths and audit linked libraries, plugins, scripts and spawned descendants on all installed platforms. Exclude removing tools from the isolated oracle.

**Files.**

- [ ] Own only `cmake/RuntimeClosure.cmake`, `tests/package/deny.json`, `modules/C084.cmake`, `tests/C084.cmake` and `docs/contracts/C084.md`. Record the path diff.

**Build.**

- [ ] In `cmake/RuntimeClosure.cmake`, implement the primary path to start without legacy runtimes. Capture its first successful result.
- [ ] Cover the boundary where operators introduce a Python child. Check that the audit fails. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C084.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Start without legacy runtimes. Confirm that CLI and Qt inference work. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C084.cmake`. Assert that CLI and Qt inference work for case 1 and the package is blocked for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, start without legacy runtimes. Record absence on trunk if new and verify the completed action on head. Save `C084-01.png`. Pass when CLI and Qt inference work on head and prior behavior remains intact.
- [ ] Lane 2. Introduce a Python child. Save `C084-02.png`. Pass when the audit fails.
- [ ] Lane 3. Inject a Node sidecar. Save `C084-03.png`. Pass when the package is blocked.
- [ ] Lane 4. Add a Rust service or Electron dependency. Save `C084-04.png`. Pass when the runtime inventory rejects it.
- [ ] Lane 5. In a clean home, start without legacy runtimes twice. Save `C084-05.png`. Pass when CLI and Qt inference work on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, introduce a Python child while a second operator runs the primary case. Save `C084-06.png`. Pass when the audit fails without affecting the other result.
- [ ] Lane 7. After a process restart, inject a Node sidecar. Save `C084-07.png`. Pass when the package is blocked with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, add a Rust service or Electron dependency. Save `C084-08.png`. Pass when the runtime inventory rejects it without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C084-09.png`. Pass when CLI and Qt inference work without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, start without legacy runtimes using the recorded revision. Save `C084-10.png`. Pass when CLI and Qt inference work and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to start without legacy runtimes and separately to observe that CLI and Qt inference work.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C084/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 30000 ms for isolated work or 60000 ms end to end. Without parity apply only absolute limits.

**Review gate.** None. C084 is not review-gated.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that the runtime inventory rejects it. Freeze children, revert the `C084` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

<a id="c085"></a>

## Assemble the private release candidate (C085)

**Depends on.** C084. Base `main`. Owner `C085` alone writes `cata/c085-rc`. Title `chore(release): assemble the private release candidate`.

Goal. Freeze reviewed per-platform digests, SBOM, notices, reproducibility logs, migration instructions and rollback receipts. Exclude creating tags, publishing or deploying.

**Files.**

- [ ] Own only `packaging/manifest.cmake`, `docs/COMPATIBILITY.md`, `docs/UPGRADE.md`, `modules/C085.cmake`, `tests/C085.cmake` and `docs/contracts/C085.md`. Record the path diff.

**Build.**

- [ ] In `packaging/manifest.cmake`, implement the primary path to assemble a complete release fixture. Capture its first successful result.
- [ ] Cover the boundary where operators omit a notice. Check that the candidate fails. Preserve the two other edge cases in lanes 3 and 4.
- [ ] Document inputs, failures and recovery in `docs/contracts/C085.md`. Run its example and obtain an independent factual review with evidence.

**You see.**

- [ ] Assemble a complete release fixture. Confirm that all package digests verify. Save the result and status.

**Verify, unit.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Run `cmake -P tests/C085.cmake`. Assert that all package digests verify for case 1 and export is blocked for case 3. Require a failing control with a deliberately wrong expectation.

**Verify, live.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked. Ten lanes on the configured `swarm workers` role at the PR head, per the boot recipe.

- [ ] Lane 1. Regression lane against trunk. On both revisions, assemble a complete release fixture. Record absence on trunk if new and verify the completed action on head. Save `C085-01.png`. Pass when all package digests verify on head and prior behavior remains intact.
- [ ] Lane 2. Omit a notice. Save `C085-02.png`. Pass when the candidate fails.
- [ ] Lane 3. Inject a local path. Save `C085-03.png`. Pass when export is blocked.
- [ ] Lane 4. Restore the previous test version. Save `C085-04.png`. Pass when the saved session opens.
- [ ] Lane 5. In a clean home, assemble a complete release fixture twice. Save `C085-05.png`. Pass when all package digests verify on both attempts without stale state.
- [ ] Lane 6. In separate worktrees, omit a notice while a second operator runs the primary case. Save `C085-06.png`. Pass when the candidate fails without affecting the other result.
- [ ] Lane 7. After a process restart, inject a local path. Save `C085-07.png`. Pass when export is blocked with no inherited handles.
- [ ] Lane 8. Using a path with spaces and non-ASCII characters, restore the previous test version. Save `C085-08.png`. Pass when the saved session opens without path corruption.
- [ ] Lane 9. Run the documented primary case directly after the second case. Save `C085-09.png`. Pass when all package digests verify without state from the preceding operation.
- [ ] Lane 10. On a fresh second machine or VM, assemble a complete release fixture using the recorded revision. Save `C085-10.png`. Pass when all package digests verify and the normalized evidence matches lane 1.

**Verify, perf.** Tests alone are not sufficient verification. A PR is verified only when its unit, live, and perf boxes are all checked.

- [ ] Metric. Measure elapsed milliseconds to assemble a complete release fixture and separately to observe that all package digests verify.
- [ ] Probe. Replay lane 1 with the Appendix D paired driver on trunk and head. Keep the fixture and timing boundaries identical.
- [ ] Baseline. Save trunk samples first in `C085/base.json`. If absent, record time to the unsupported result separately.
- [ ] Rule. Fail above 110% of comparable trunk median or above 180000 ms for isolated work or 360000 ms end to end. Without parity apply only absolute limits.

**Review gate.** None. C085 is not review-gated.

**Merge.**

- [ ] Risk. If case 4 breaks, users lose the guarantee that the saved session opens. Freeze children, revert the `C085` squash by reviewed PR and retest case 4 against the restored snapshot.
- [ ] Done when the coordinator verifies unit, live, performance, documentation, bot triage and applicable approval evidence at the recorded patch and CI is green on the final head.
- [ ] Recheck current trunk and patch ID. The owner automatically squash-merges under the program rules and records the confirmed merge SHA.

## Close the program

- [ ] Require every box and all parent merges to have receipts. Re-run the parity ledger on the integrated candidate. Do not equate merged branches with a releasable product.
- [ ] Report each verdict, merged SHA, waiver countersign, operator review, resource limit and blocked platform. Return private artifact links. Cancel the sentinel. Await separate release authorization.

## Appendix A. Prototype evidence

The reference is [Strata at the pinned revision](https://github.com/Niko1221/Strata/tree/464a7bde8c67caf98a65a971fa8bc9856720941c). Keep `464a7bde8c67caf98a65a971fa8bc9856720941c` fixed in C003. The local `cpp-native` branch points there, but `docs/NATIVE_CPP.md` and `native/` were untracked during inspection. Do not attribute them to the commit. Archive a private source digest before relying on them. All relative prototype paths below refer to that original workspace, not Cata. Do not ship those files as evidence of a Cata build.

| Question | Observed evidence | Limit |
| --- | --- | --- |
| Can FTLC build the helper? | The isolated Linux x64 FTLC 0.4.28 probe recorded reader SHA-256 `b6442d88f32ce6c112fadd2797537cdfac1a9ca731d5c4b0dbcb0f5b47564d05` and protocol 1 error 5 on truncated metadata. The digest matches `native/results/gguf.json`. | The saved result has three cases with twelve timed records each and eight rejection entries. It does not measure model loading, weight throughput or isolated peak RSS. |
| Can one compiler handle the device? | For `engine/src/core/device.cu`, FTLC exited 1 on `blockIdx` and launch syntax. The NVIDIA probe produced an ELF object. | One compilation unit is not a GPU distribution test. C020 to C023 own hardware proof. |
| Is the host already equivalent? | `native/CMakeLists.txt` selects the FTLC helper and Qt system targets. `native/main.cpp` dispatches serve, tokenize and client calls. `native/README.md` describes one greedy generation at a time. | The existing host is not the parity oracle. The ID-array diagnostic must stay separate from the public completions contract in `docs/DETAILS.md`. |
| What inference evidence exists? | `native/results/inkling.json` contains 12 measured samples with 96 output IDs on seeded random weights. `native/bench_inference.py` checks the HTTP result against the Python adapter before recording. `native/results/qwen4.json` contains six arithmetic answers. `native/results/qwen4-engine.txt` contains six log lines. | The adapter and HTTP measurements cover different operations. The short Qwen4 answers do not establish sustained decode, cold startup, concurrency or reference speedup. |
| Which UI has been observed? | Local screenshots `build-native/desktop-ink.png` and `build-native/desktop-qwen.png` show token and text turns. The previous implementation notes are in `docs/NATIVE_CPP.md`. | Neither screenshot verifies a packaged Cata app or multi-session isolation. |

## Appendix B. Alternatives rejected

- The prototype links system Qt targets. FTLC's [documented build model](https://github.com/rysana-os/ftlc/blob/0.4.28/docs/differences.md#building) accepts library sources but rejects prebuilt libraries. A Qt build from source with FTLC remains untested. Use FTLC for standalone tools only after a native compile and behavior probe per target. Use GCC or Clang for system libraries. Keep NVCC, HIP, oneAPI SYCL and Apple Metal toolchains. Record the compiler and target for every artifact. Never silently substitute a compiler or advertise unverified support.
- Keep the engine in a resident process. A shared-library ABI would couple worker lifetimes to the UI. The host owns authentication, templates and admission. The worker owns weights and KV storage. C026 owns references to reusable prefixes, not a second copy of KV. Dispatch by epoch, slot and request ID. Never carry cancellation across a restart.
- Do not copy the prototype or the entire fork into the new repository. Compare separate release builds. The reference may use legacy tools in a separate sandbox. The installed Cata clients, services, updaters and child processes cannot require them. Browser assets may run in the user's browser, not in an embedded Electron service.
- Automatic merge replaces the previous operator-merge policy. The dependency graph expresses prerequisites, not stacked base branches. Review media still requires the operator. A missing decision pauses only affected work.

## Appendix C. Risks

| Owners | Release blocker and response |
| --- | --- |
| C001 to C003 | [Strata's MIT license](https://github.com/Niko1221/Strata/blob/464a7bde8c67caf98a65a971fa8bc9856720941c/LICENSE) names Niko1221 and the Strata contributors. Retain the copyright and permission text for copies or substantial portions. Do not imply endorsement. Confirm rights for untracked prototype contributions separately. |
| C002, C018, C020 to C023 | Preserve distinct MIT notices such as `engine/third_party/libstrix/NOTICE.md`. Respect the source, binary and no-endorsement conditions in `engine/third_party/zstd-dec/LICENSE`. Inventory Apache license texts, applicable NOTICE files, change notices and LLVM exceptions separately. Resolve the Project Maya attribution in `engine/src/inkling2/ink_gguf_loader.h` before reuse. Do not infer permission from the root license. |
| C005, C008 | [FTLC 0.4.28 terms](https://github.com/rysana-os/ftlc/blob/0.4.28/LICENSE) include an MIT notice and a compiled-program runtime exception. Distinguish shipping compiler copies from shipping outputs. Review third-party terms and the Linux non-PIE limitation. Isolate untrusted files with resource caps and read-only access. |
| C031 to C037 | Check each model, tokenizer, template and generated table separately. `tools/packaging/nemochonk/NOTICE-nemochonk.txt` describes separate model terms. Never bundle proprietary weights or private settings. Keep gated downloads explicit. Preserve user files on rollback. |
| C064, C074, C077 to C080 | Inventory exact Qt modules, plugins, fonts, media, SDK and runtime versions and verify redistribution, source availability and relinking obligations before staging. `tools/packaging/notices/llvm-openmp.txt` leaves additional AMD terms unresolved. Require separately installed dependencies or stop that package. Do not ship a component on uncertain rights. |
| C027 to C030, C050, C076 | Exercise disconnect and slot reuse under load. Fail on any stale token, unauthorized tool, leaked key or orphaned child. Keep remote sharing opt-in. |
| C078 to C085 | Package candidates are provisional until rebuilt at a common integrated SHA. Missing hardware, unknown rights, untested Qt interactions or incomparable measurements block the corresponding claims. Use QTest plus a real window because the browser control guide alone cannot verify Qt. |

## Appendix D. Links and reading list

Use the [pinned source tree](https://github.com/Niko1221/Strata/tree/464a7bde8c67caf98a65a971fa8bc9856720941c) for the paths below. Use `/how` on C003, C013, C024, C038, C054 and C064. Require `/interrogate` for C002, C027 to C030, C039, C049 to C052, C070 and C076 to C085. Keep a private `/show-me-your-work` log per PR and a coordinator index. Read `skills/poteto-mode/references/omp-control-cli.md`, `omp-control-ui.md` in the same directory and `skills/benchmark-checklist/SKILL.md` in the P Stack checkout.

### Reference contract matrix

| Owners | Oracle and mandatory coverage |
| --- | --- |
| C003, C083 | Inventory every documented and registered user command, flag, endpoint, screen, data format, model tuple and installation operation. Assign each a fixture, owner ID and normalized expected outcome. Record old versus new names explicitly. Allow only reviewed nondeterministic fields such as timestamps, not changed errors or missing features. Block missing entries and split uncovered behavior before closing the ledger. |
| C008 to C015 | Compare `terminal/crates/strata-gguf-preflight`, `terminal/strata_control/gguf_preflight.py`, `terminal/tools/strata_tokenizer.py` and family templates. Replay the header cap, array limits, type tables, Unicode, role markers, reasoning, tool results and stop IDs. |
| C016 to C030 | Inspect `terminal/serve/server.py`, family adapters and `engine/src/inkling2/ink_serve.h`. Replay READY capabilities, differing DONE layouts, batch frames and fatal errors. Verify context slack, seed and top-k behavior for each family. Use the actual CMake backend for each supported tuple. |
| C031 to C037, C054 to C063 | Compare `docs/TERMINAL.md`, `terminal/strata_cli/cli.py` and `terminal/strata_control/`. Cover install directories, custom builds, reset versus removal, launch defaults, presets, download status, profile history, repair, logs, setup, connect, operation history, shell completions, quiet output and signal exits. |
| C038 to C053 | Trace `docs/DETAILS.md`, `terminal/serve/server.py`, `terminal/tools/strata_mcp.py` and `terminal/serve/mcp.py`. Replay aliases, malformed messages, stop and usage events, tool fallback, stateless responses, admission, count tokens, local control, opt-in tools and authenticated media. |
| C064 to C080 | Compare `app/desktop`, `app/host` and `terminal/serve/web`. Exercise first run, orientation, sessions, compaction, agent modes, sharing, permissions, history, settings, diagnostics, recovery, update and uninstall on clean hosts. |

### Paired driver and release benchmarks

1. Establish correctness before timing. Use the same real fixture on both sides. Freeze branch SHAs, model and tokenizer digests, quantization, compiler flags, driver, OS, CPU affinity, thread count, device, memory budgets, cache policy, context, seed and request trace. Reject changed work or mismatched output. Record failures, timeouts, retries and useful work separately. Use clean release builds, not development servers.
2. For every PR record a trunk observation first. Use an external monotonic clock around the action and around the end-to-end wait. Time the work, not the test runner build, except for build PRs. Before C007 use a process timer and saved transcript. After C007 use its driver from a separate tools checkout for both revisions. Alternate three ABBA blocks after a warmup per side. Collect six samples per side, median, range and host load. For missing behavior record actual rejection latency or measured absence detection on trunk. Do not invent a successful baseline. Measure the isolated new work and the full outcome on head against the stated absolute limits. These are proposed limits, not historical measurements.
3. For C082 compare the pinned Strata release and integrated Cata build separately from the trunk regression check. Pair CLI with CLI, HTTP with HTTP and device kernel with the same device kernel. Rebuild and repeat at C085. Keep the frozen `docs/BENCHMARK_PROTOCOL.md` draft suite and its `terminal/bench/prompts/standard-v1` separate from custom tracks. Never report a quick run as a standard score.
4. Split cold process launch to ready, cold model load to first usable request, and warm service time. Include source and cache state. Measure weight loading separately from downloads. Measure TTFT from request submission to first nonempty generated token, excluding role-only events. Divide newly evaluated input tokens by prefill seconds. Divide tokens after the first by first-to-last token seconds for decode. Discard no early stops. Mark insufficient decode samples separately.
5. Sweep prompt lengths 128, 1024 and 4096 within supported context. Target 128 and 512 generated tokens at concurrency 1, 2, 4 and 8 up to the advertised limit. Keep an overload case separate. Record completed requests and accepted output tokens per wall second, queue delay, errors, cancellations and cache hits. Use at least 1000 completed observations per side and cell for p50, p95 and p99 request and TTFT percentiles by nearest rank. Report individual cold trials separately. Label smaller sets exploratory and do not infer tail latency.
6. Record process-tree CPU seconds divided by wall time in core equivalents, peak RAM from isolated process groups, and sampled peak VRAM above idle every 20 ms using vendor counters. Distinguish shared memory on Apple. Record bytes per stripped executable and total installed bytes. Profile separately from timed runs. Check generator saturation, clocks, I/O and memory bandwidth. Exclude no failed requests from reliability counts.
7. Reject unequal work, new errors, or missing evidence. On comparable release tracks fail over 10% median latency growth, over 15% p95 or p99 growth, over 10% throughput loss, or over 10% growth in CPU per token, peak RAM, VRAM or binary footprint. Recheck noisy regressions with independent paired runs. If spread hides the difference, report inconclusive and keep the performance gate open. Do not claim a speedup without identifying the limiter. Store raw per-trial JSON, summary, counter logs and fixture digests in private evidence storage. Never publish local machine artifacts, user configuration, secrets, prompts from real users or weights.
