# Day 2 evidence map (SAFINA-D02)

Raw files stay in each chapter folder; they are listed with sha256 in
`../../evidence/safina/day-02/manifest.json`.

| Chapter | Prediction | Fault evidence | Repair / regression |
|---|---|---|---|
| 5 | `../CH05/prediction.txt` | `../CH05/overlap_link.log`, `../CH05/overlap.map` | `../CH05/repaired.map`, `../CH05/repaired.elf` |
| 6 | `../CH06/prediction.txt` | `../CH06/big.map`, `../CH06/nokeep.map` | `../CH06/repaired.map`, `../CH06/margin.txt` |
| 7 | `../CH07/prediction.txt` | `../CH07/short_bss.log`, `../CH07/skip_data.log` | `../CH07/repaired.log`, `../CH07/end.log` |
| 8 | `../CH08/prediction.txt` | `../CH08/skip_bss_a5.log`, `../CH08/early_helper_a5.log` | `../CH08/repaired_a5.log`, `../CH08/repaired_5a.log` |
| 9 | `../CH09/prediction.txt` | `../CH09/off_by_one.log` | `../CH09/repaired.log` |
