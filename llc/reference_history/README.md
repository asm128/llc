# Historical reference managers

These headers preserve the original late GODS `GSystem` pooled reference manager and early NWOL reference families, including the page blocks, per-page free stacks, quick allocation stack, and simple per-object template pointer. The manager headers are source snapshots. The historical memory dependency is intentionally omitted because LLC already provides its evolved implementation in llc_memory.h. They are not added to `llc.vcxproj` and are not part of the active LLC API.

- `gods/GCore_instance_manager_common.h`: GODS page manager and LIFO recycled reference slots.
- `nwol/gref_manager_nco.h`, `gref_manager_obj.h`, `gref_manager_pod.h`: early NWOL pooled manager, with its companion reference and pointer headers.
- `nwol/nwol_ptr.h`: separate simple template reference/pointer implementation.

The active LLC `llc_ref.h` is the existing simple template path. The pooled template adaptation belongs in separate LLC headers; it must retain the original record and block shape and demonstrate reuse before replacing any consumer.

