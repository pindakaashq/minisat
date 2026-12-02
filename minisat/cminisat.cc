#include "minisat/cminisat.h"
#include "minisat/core/Solver.h"

namespace Minisat {

// Exposes the IPASIR and IPASIR-UP functionality of 'Solver' using the
// integer literals of the C interface.
class SolverInterface : public Solver {
public:
    void ensureVar(Var var) {
        while (var >= nVars()) {
            newVar();
        }
    }

    // IPASIR interface
    void add(int lit) {
        if (lit) {
            ensureVar(intToVar(lit));
            add_tmp.push(intToLit(lit));
        } else {
            addClause_(add_tmp);
            add_tmp.clear();
        }
    }
    void assume(int lit) {
        ensureVar(intToVar(lit));
        assumptions.push(intToLit(lit));
    }
    int solve() {
        lbool status = solve_();
        clearInterrupt();
        add_tmp.clear();
        assumptions.clear();
        if (status == l_True) {
            return 10;
        } else if (status == l_False) {
            return 20;
        } else {
            return 0;
        }
    }
    int val(int lit) {
        Var v = intToVar(lit);
        // Variables declared after the last solve call are unconstrained.
        if (v >= model.size()) {
            return -lit;
        }
        lbool value = modelValue(intToLit(lit));
        assert(value != l_Undef);
        return value == l_True ? lit : -lit;
    }
    bool failed(int lit) {
        return conflict.has(intToLit(-lit));
    }

    // IPASIR-UP interface
    void add_observed_var(int var) {
        ensureVar(intToVar(var));
        Solver::add_observed_var(var);
    }
    void phase(int lit) {
        ensureVar(intToVar(lit));
        setPolarity(intToVar(lit), lit < 0 ? l_True : l_False);
    }
    void unphase(int lit) {
        ensureVar(intToVar(lit));
        setPolarity(intToVar(lit), l_Undef);
    }
};

} // namespace Minisat

using namespace Minisat;

extern "C" {

struct CMiniSat : public SolverInterface {};

CMiniSat *cminisat_init (void) { return new CMiniSat(); }
void cminisat_release (CMiniSat *slv) { delete slv; }

void cminisat_add (CMiniSat *slv, int lit) { slv->add(lit); }
void cminisat_assume (CMiniSat *slv, int lit) { slv->assume(lit); }
int cminisat_solve (CMiniSat *slv) { return slv->solve(); }
int cminisat_val (CMiniSat *slv, int lit) { return slv->val(lit); }
int cminisat_failed (CMiniSat *slv, int lit) { return slv->failed(lit); }

void cminisat_set_terminate (CMiniSat *slv, void *state,
                             int (*terminate) (void *state)) {
    slv->set_terminate(state, terminate);
}
void cminisat_set_learn (CMiniSat *slv, void *state, int max_length,
                         void (*learn) (void *state, int *clause)) {
    slv->set_learn(state, max_length, learn);
}

int cminisat_declare_one_more_variable (CMiniSat *slv) {
    slv->newVar();
    return slv->nVars();
}
int cminisat_declare_more_variables (CMiniSat *slv, int number_of_vars) {
    for (int i = 0; i < number_of_vars; i++) {
        slv->newVar();
    }
    return slv->nVars();
}

void cminisat_phase (CMiniSat *slv, int lit) { slv->phase(lit); }
void cminisat_unphase (CMiniSat *slv, int lit) { slv->unphase(lit); }

void cminisat_connect_external_propagator (CMiniSat *slv,
                                           CExternalPropagator prop) {
    slv->connect_external_propagator(prop);
}
void cminisat_disconnect_external_propagator (CMiniSat *slv) {
    slv->disconnect_external_propagator();
}

void cminisat_add_observed_var (CMiniSat *slv, int var) { slv->add_observed_var(var); }
void cminisat_remove_observed_var (CMiniSat *slv, int var) { slv->remove_observed_var(var); }
void cminisat_reset_observed_vars (CMiniSat *slv) { slv->reset_observed_vars(); }
bool cminisat_is_decision (CMiniSat *slv, int lit) { return slv->is_decision(lit); }
void cminisat_force_backtrack (CMiniSat *slv, size_t new_level) { slv->force_backtrack(new_level); }

void cminisat_connect_fixed_listener (CMiniSat *slv,
                                      CFixedAssignmentListener listener) {
    slv->set_fixed_listener(listener.data, listener.notify_fixed_assignment);
}
void cminisat_disconnect_fixed_listener (CMiniSat *slv) {
    slv->set_fixed_listener(nullptr, nullptr);
}

} // extern "C"
