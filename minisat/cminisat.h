#ifndef _cminisat_h_INCLUDED
#define _cminisat_h_INCLUDED

/*------------------------------------------------------------------------*/
#ifdef __cplusplus
extern "C" {
#endif
/*------------------------------------------------------------------------*/

#include <stdbool.h>
#include <stddef.h>

// C wrapper for MiniSat following IPASIR, IPASIR-UP, and the CaDiCaL C API.
// The callback structs have the same layout as the ones of CaDiCaL's
// 'ccadical.h'.

typedef struct CMiniSat CMiniSat;

CMiniSat *cminisat_init (void);
void cminisat_release (CMiniSat *);

void cminisat_add (CMiniSat *, int lit);
void cminisat_assume (CMiniSat *, int lit);
int cminisat_solve (CMiniSat *);
int cminisat_val (CMiniSat *, int lit);
int cminisat_failed (CMiniSat *, int lit);

void cminisat_set_terminate (CMiniSat *, void *state,
                             int (*terminate) (void *state));
void cminisat_set_learn (CMiniSat *, void *state, int max_length,
                         void (*learn) (void *state, int *clause));

// Declare new variables, returning the (largest) new variable index.
int cminisat_declare_one_more_variable (CMiniSat *);
int cminisat_declare_more_variables (CMiniSat *, int number_of_vars);

void cminisat_phase (CMiniSat *, int lit);
void cminisat_unphase (CMiniSat *, int lit);

/*------------------------------------------------------------------------*/

struct _CExternalPropagator {
  void *data;
  bool is_lazy;
  bool are_reasons_forgettable;
  void (*notify_assignment) (void *data, const int *lits, size_t size);
  void (*notify_new_decision_level) (void *data);
  void (*notify_backtrack) (void *data, size_t new_level, bool restart);
  bool (*check_found_model) (void *data, const int *model, size_t size);
  int (*decide) (void *data);
  int (*propagate) (void *data);
  int (*add_reason_clause_lit) (void *data, int propagated_lit);
  bool (*has_external_clause) (void *data, bool *is_forgettable);
  int (*add_external_clause_lit) (void *data);
};
typedef struct _CExternalPropagator CExternalPropagator;

void cminisat_connect_external_propagator (CMiniSat *,
                                           CExternalPropagator prop);
void cminisat_disconnect_external_propagator (CMiniSat *);

void cminisat_add_observed_var (CMiniSat *, int var);
void cminisat_remove_observed_var (CMiniSat *, int var);
void cminisat_reset_observed_vars (CMiniSat *);
bool cminisat_is_decision (CMiniSat *, int lit);
void cminisat_force_backtrack (CMiniSat *, size_t new_level);

struct _CFixedAssignmentListener {
  void *data;
  void (*notify_fixed_assignment) (void *data, int lit);
};
typedef struct _CFixedAssignmentListener CFixedAssignmentListener;

// The listener is notified of root-level assignments found after it connects.
void cminisat_connect_fixed_listener (CMiniSat *,
                                      CFixedAssignmentListener listener);
void cminisat_disconnect_fixed_listener (CMiniSat *);

/*------------------------------------------------------------------------*/
#ifdef __cplusplus
}
#endif
/*------------------------------------------------------------------------*/

#endif
