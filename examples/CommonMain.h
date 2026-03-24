// CommonMain.h -- Stuff common to all mains.

/*
 * Copyright (C) 1998, 2003-2005 Tudor Hulubei <tudor@hulubei.net>.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as
 * published by the Free Software Foundation; either version 2, or (at
 * your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA,
 * 02111-1307, USA.
 */

// $Id: CommonMain.h,v 1.159 2009/01/10 21:04:31 tudor Exp $

#ifndef _CSP_EXAMPLES_CommonMain_H
#define _CSP_EXAMPLES_CommonMain_H


#include <vector>
#include <string>

#include "Conversions.h"
#include "CommonOptions.h"


/// The name of this program.
extern std::wstring g_program;

/// The randomizer object used to generate pseudo-random integers.
extern csp::Randomizer* g_randomizer;

/// The seed used for the random number generator.
extern unsigned int g_seed;

/// The set of common options.
extern CommonOptions g_options;


unsigned long arg2ul(const wchar_t* message);
double arg2d(const wchar_t* message);
void usage();
void configureLogging();
int sanityChecks(int argc, char* argv[]);
bool isTeleType(int fd);
int getProcessId();
void printUnknownCharacterError(int c);
void parseHeuristicSpecification(
    std::wstring& name,
    double& quality,
    double& equivalence,
    std::vector<std::pair<double, double> >& intervals,
    bool& analysis);


#define COMMON_CSP_DEFINES \
    CSP_HELP = 0x100,\
    CSP_FANCY,\
    CSP_VERIFY,\
    CSP_CONSISTENCY_ONLY,\
    CSP_NODE_LIMIT,\
    CSP_HEIGHT_LIMIT,\
    CSP_NO_PROCESSING,\
    CSP_AC2000_RATIO,\
    CSP_SYSTEM_PRNG,\
    CSP_ENGINE_SEED,\
    CSP_SAVE_PROBLEM,\
    CSP_LOAD_PROBLEM,\
    CSP_SAVE_SOLUTIONS,\
    CSP_LOAD_SOLUTIONS,\
    CSP_STATIC_OPTIMISM,\
    CSP_DYNAMIC_OPTIMISM,\
    CSP_STATIC_OPTIMISM_BUCKETING,\
    CSP_DYNAMIC_OPTIMISM_BUCKETING,\
    CSP_SECOND_SEARCH_OFF,\
    CSP_GREEDY_SINGLETON_INSTANTIATION,\
    CSP_DEACTIVATE_LOOSE_CONSTRAINTS,\
    CSP_PROBLEM_GRAPH,\
    CSP_PROBLEM_GRAPH_DEPTH,\
    CSP_SEARCH_TREE,\
    CSP_SEARCH_TREE_DEPTH,\
    CSP_STATISTICS,\
    CSP_EXPENSIVE_STATISTICS,\
    CSP_CONSTRAINEDNESS,\
    CSP_AVERAGE_UNINSTANTIATED_VARIABLES,\
    CSP_AVERAGE_MODIFIED_VARIABLES,\
    CSP_AVERAGE_DOMAIN_SIZE,\
    CSP_AVERAGE_ACTIVE_CONSTRAINTS,\
    CSP_AVERAGE_VARIABLE_DEGREE,\
    CSP_AVERAGE_CONSTRAINEDNESS,\
    CSP_AVERAGE_CONSTRAINT_DENSITY,\
    CSP_AVERAGE_CONSTRAINT_TIGHTNESS,\
    CSP_AVERAGE_LOOSE_CONSTRAINTS,\
    CSP_AVERAGE_LEAF_DEPTH,\
    CSP_NODES,\
    CSP_LEAVES,\
    CSP_REFUTATION_VARIABLES,\
    CSP_EXTRA_PROPAGATION_STATISTICS,\
    CSP_VARIABLE_SELECTION_COUNTERS,\
    CSP_LAST_PATH_SELECTIONS,\
    CSP_BACKDOOR,\
    CSP_BACKTRACKS,\
    CSP_BRANCHING_ASSIGNMENTS,\
    CSP_HEURISTIC_MISTAKES,\
    CSP_RA,\
    CSP_RA_IST_HEURISTIC,\
    CSP_RA_RRR_HEURISTIC,\
    CSP_RA_RRR_NODE_LIMIT_OFF,\
    CSP_RA_HEURISTIC,\
    CSP_RA_TIME_LIMIT,\
    CSP_RA_DEPTH_LIMIT,\
    CSP_RA_FLEXIBILITY,\
    CSP_RA_REFUTATIONS_LIMIT,\
    CSP_RA_REFUTATION_SIZE_GOAL,\
    CSP_RA_LOOK_AHEAD_LEVEL,\
    CSP_RA_NO_ITERATIVE_DEEPENING,\
    CSP_RA_RAPID_RANDOMIZED_RESTARTS,\
    CSP_RA_INITIAL_REDUCTION,\
    CSP_RA_REDUCTION,\
    CSP_RA_PROGRESS_REPORTING_DEPTH_LIMIT,\
    CSP_RA_LOWER_BOUND_LOOK_AHEAD_LEVEL,\
    CSP_RA_DYNAMIC_UPPER_BOUND_THRESHOLD,\
    CSP_RA_RESTRICTED,\
    CSP_RA_RANDOMLY_RESTRICTED,\
    CSP_RA_CACHING,\
    CSP_RA_OPTIMISM

#define COMMON_HELP \
L" General options:\n\n"\
L"  --help                this help message; defaults between parenthesis.\n"\
L"  -q, --quiet           don't print solutions, just count them.\n"\
L"  --system-prng         use the system's pseudo-random number generator\n"\
L"                        by default we use the algorithm presented in\n"\
L"                        'Numerical Recipes in C' by William H. Press.\n"\
L"  -s, --seed=[S]        initialize the random number generator to `S'.\n"\
L"  --engine-seed=[S]     create a second seed to be used right before\n"\
L"                        starting the search, so that we can randomize\n"\
L"                        the algorithms over several runs, but keep\n"\
L"                        them all working on the same problem instance.\n"\
L"                        S=0 doesn't alter the existing seed.\n"\
L"  -n N                  request `N' solutions.\n"\
L"  -a, --all             request all the solutions.\n"\
L"  -t, --time-limit=S    timeout in `S' seconds if no solution is found.\n"\
L"  --node-limit=N        limit the number of nodes to `N'.  This\n"\
L"                        requires `--nodes' and so it activates it.\n"\
L"                        Note that nodes are counted upon backtracking.\n"\
L"  --height-limit=L      limit the difference between the shallowest and\n"\
L"                        and the deepest level where backtracking may\n"\
L"                        occur during search.\n"\
L"  -m, --memory=M        limit the heap+stack memory used to `M' Kb.\n"\
L"  -b, --branching=B     the branching algorithm\n"\
L"                        [test|k-way|binary|nc|lc|lc-mc].\n"\
L"  -f, --filter=F        the filter [dummy|bc|fp|ac1|ac3|ac3d|ac3x|\n"\
L"                        ac8|ac2000|ac2001|propagate] (propagate).\n"\
L"  -r, --retraction=R    the retraction method [chronological|cbj]\n"\
L"                        (chronological).\n"\
L"  -h, --heuristic=H     append `H' to the list of variable or value\n"\
L"                        ordering heuristics.  Multiple -h options are\n"\
L"                        accepted, and the heuristics are applied in the\n"\
L"                        order in which their corresponding switches are\n"\
L"                        given.  Currently only variable and value\n"\
L"                        ordering heuristics are implemented.\n"\
L"                        Variable ordering heuristics:\n"\
L"                          min-domain-variable,\n"\
L"                          max-domain-variable,\n"\
L"                          max-degree-variable,\n"\
L"                          min-degree-variable,\n"\
L"                          static-max-impact-variable,\n"\
L"                          static-min-impact-variable,\n"\
L"                          dynamic-max-impact-variable,\n"\
L"                          dynamic-min-impact-variable,\n"\
L"                          min-branching-variable,\n"\
L"                          max-branching-variable,\n"\
L"                          min-domain/degree-variable,\n"\
L"                          max-domain/degree-variable,\n"\
L"                          min-domain/weighted-degree-variable,\n"\
L"                          max-domain/weighted-degree-variable,\n"\
L"                          max-domain-wipeouts-variable,\n"\
L"                          min-domain-wipeouts-variable,\n"\
L"                          max-weighted-degree-variable,\n"\
L"                          min-weighted-degree-variable,\n"\
L"                          static-max-solution-probability-variable,\n"\
L"                          static-min-solution-probability-variable,\n"\
L"                          dynamic-max-solution-probability-variable,\n"\
L"                          dynamic-min-solution-probability-variable,\n"\
L"                          random-variable,\n"\
L"                          lexical-variable\n"\
L"                          min-value-variable (Queens),\n"\
L"                          min-score-variable (Spheres),\n"\
L"                          max-score-variable (Spheres),\n"\
L"                          column-zero-variable (QuasiGroup),\n"\
L"                        Value ordering heuristics:\n"\
L"                          static-min-conflicts-value,\n"\
L"                          static-max-conflicts-value,\n"\
L"                          dynamic-min-conflicts-value,\n"\
L"                          dynamic-max-conflicts-value,\n"\
L"                          max-solution-probability-value,\n"\
L"                          min-solution-probability-value,\n"\
L"                          max-branching-value,\n"\
L"                          min-branching-value,\n"\
L"                          min-failures-value,\n"\
L"                          max-failures-value,\n"\
L"                          max-min-domain-value,\n"\
L"                          min-min-domain-value,\n"\
L"                          random-value,\n"\
L"                          lexical-value,\n"\
L"                          acceptable-weight (Random)\n"\
L"                        The heuristic's quality, depth ranges, the\n"\
L"                        analysis flag & equivalence can be specified,\n"\
L"                        after the name, colon-separated, like this:\n"\
L"                          -h min-domain-variable:0.89:20-40:off:0.7\n"\
L"  --ac2000-ratio=R      set the AC2000 filter's ratio to `R' (0.2).\n"\
L"  -b, --beep=S          beep if the search took longer than `S'\n"\
L"                        seconds.\n"\
L"  -p, --predictable     cause the library to behave in a predictable\n"\
L"                        way, i.e. keep the order of variables and\n"\
L"                        constraints stable during backtracking (false).\n"\
L"  --static-optimism=%   turn on static optimistic in search; the\n"\
L"                        argument is the percentage of values that are\n"\
L"                        to be removed from the domain of each variable;\n"\
L"                        values are sorted before search with the first\n"\
L"                        value ordering heuristic.\n"\
L"  --dynamic-optimism=%  turn on dynamic optimistic in search; the\n"\
L"                        argument is the percentage of values that are\n"\
L"                        to be removed from the domain of each variable;\n"\
L"                        values are sorted during search with the first\n"\
L"                        value ordering heuristic.\n"\
L"  --static-optimism-bucketing\n"\
L"                        turn on bucketing in static optimism, i.e.\n"\
L"                        group together values that are considered\n"\
L"                        equally good by the heuristic.\n"\
L"  --dynamic-optimism-bucketing\n"\
L"                        turn on bucketing in dynamic optimism, i.e.\n"\
L"                        group together values that are considered\n"\
L"                        equally good by the heuristic.\n"\
L"  --second-search-off   no second search when optimistic search fails\n"\
L"  --greedy              turn on greedy instantiation of singletons.\n"\
L"                        Singletons are immediately removed from the\n"\
L"                        list of active variables, reducing the depth\n"\
L"                        of the search tree.  Such singletons are not\n"\
L"                        counted in node/leaf/backtracks statistics.\n"\
L"  --deactivate-loose-constraints\n"\
L"                        deactivate constraints that become loose, i.e.\n"\
L"                        tightness=0.  This can increase the accuracy of\n"\
L"                        some degree-based heuristics and reveal the\n"\
L"                        underlying problem structure.\n"\
L"  -V, --log-verbosity-level=L\n"\
L"                        set the log level [info|error|warning|notice|\n"\
L"                        debug0|debug1|debug2|debug] (notice).\n"\
L"  -l, --log=[P]         enable logging for categories matching patterns\n"\
L"                        in P; P is a comma separated list of patterns;\n"\
L"                        if P is empty, logging is on for all categories\n"\
L"                        (csp::Log,main,$Problem).\n"\
L"  -i, --indentation     turn on logging indentation.\n"\
L"  --fancy               display solutions in a fancy way, if possible.\n"\
L"  --verify              verify the solution.\n"\
L"  --consistency-only    verify consistency using filter, don't search.\n"\
L"  --no-processing       don't enforce consistency, don't search\n"\
L"                        useful in conjunction with --save-problem.\n"\
L"  --problem-graph=STEM  generate a graph of the current (sub)problem in\n"\
L"                        AT&T's Graphviz DOT format.  Put it in a file\n"\
L"                        named `STEM-pg-[downwards|upwards].dot'.  The\n"\
L"                        graph can be later converted to a PNG file\n"\
L"                        with Graphviz's tools.  `twopi' is recommended\n"\
L"                        for large problems.  Typical use:\n"\
L"                            twopi STEM-pg-upwards.dot -Tpng -oSTEM-pg-upwards.png\n"\
L"  --problem-graph-depth=D\n"\
L"                        automatically trigger the generation of the\n"\
L"                        graph at depth `D'.  Unless D==0,\n"\
L"                        the graph will be that of a subproblem.\n"\
L"  --search-tree=STEM\n"\
L"                        generate a search (sub)tree in AT&T's\n"\
L"                        Graphviz DOT format.  Put it in a file named\n"\
L"                        `STEM-st.dot'.  The graph can be later converted\n"\
L"                        to a PNG file with Graphviz's tools. `twopi'\n"\
L"                        is recommended for large trees.  Typical use:\n"\
L"                            twopi STEM-st.dot -Tpng -oSTEM-st.png\n"\
L"                        Note that the search tree will be nicely\n"\
L"                        labeled only if --last-path-selections is\n"\
L"                        given.\n"\
L"  --search-tree-depth=D\n"\
L"                        automatically trigger the generation of the\n"\
L"                        search (sub)tree at depth `D'.  Unless D==0,\n"\
L"                        the result will be a subtree.\n"\
L"\n"\
L"  --load-problem=STEM\n"\
L"                        load the problem from `STEM-problem.txt'.\n"\
L"  --save-problem=STEM\n"\
L"                        save the problem into `STEM-problem.txt'.\n"\
L"  --load-solutions=STEM\n"\
L"                        load the problem's solutions from\n"\
L"                        `STEM-solutions.txt'.\n"\
L"  --save-solutions=STEM\n"\
L"                        save the problem's solutions into\n"\
L"                        `STEM-solutions.txt'.\n"\
L"\n"\
L" Statistics:\n"\
L"\n"\
L"  --statistics\n"\
L"                        compute and report statistics that are not very\n"\
L"                        time consuming.  They includes the following:\n"\
L"  --average-uninstantiated-variables\n"\
L"                        compute and report the average number of\n"\
L"                        uninstantiated variables at each depth.\n"\
L"  --average-modified-variables\n"\
L"                        compute and report the average number of\n"\
L"                        variables modified at each depth.\n"\
L"  --average-domain-size\n"\
L"                        compute and report the average domain size,\n"\
L"                        average minimum domain size and average\n"\
L"                        maximum domain size at each depth.\n"\
L"  --average-active-constraints\n"\
L"                        compute and report the average number of active\n"\
L"                        constraints at each depth.\n"\
L"  --average-variable-degree\n"\
L"                        compute and report the average variable degree\n"\
L"                        at each depth, i.e. the average number of other\n"\
L"                        variables it is still connected to.\n"\
L"  --average-constraint-density\n"\
L"                        compute and report the average constraint\n"\
L"                        density at each depth.\n"\
L"  --average-loose-constraints\n"\
L"                        compute and report the average number of loose\n"\
L"                        constraints at each depth.\n"\
L"  --average-leaf-depth\n"\
L"                        compute and report the average leaf depth.\n"\
L"  --nodes\n"\
L"                        compute and report the number of nodes touched\n"\
L"                        by search, including the number of nodes per\n"\
L"                        depth for each mistake point (per solution).\n"\
L"  --leaves\n"\
L"                        compute and report the number of leaves touched\n"\
L"                        touched by search, including the number of\n"\
L"                        nodes per depth for each mistake point (per\n"\
L"                        solution).\n"\
L"  --refutation-variables\n"\
L"                        compute and report the variables involved in\n"\
L"                        each refutation rooted at a mistake point.\n"\
L"  --extra-propagation-statistics\n"\
L"                        compute and report statistics about additional\n"\
L"                        propations performed by certain branching\n"\
L"                        methods.\n"\
L"  --variable-selection-counters\n"\
L"                        compute and report the variable selection\n"\
L"                        counters for each depth.\n"\
L"  --last-path-selections\n"\
L"                        compute and report the variable and value\n"\
L"                        selections made on the last path traversed,\n"\
L"                        usually the one that led to the solution.\n"\
L"  --backdoor\n"\
L"                        compute and report the backdoor variables for\n"\
L"                        each solution.\n"\
L"  --backtracks\n"\
L"                        report the total and per depth number of\n"\
L"                        backtracks for each solution.\n"\
L"  --branching-assignments\n"\
L"                        compute and report the branching assignments for\n"\
L"                        each solution.\n"\
L"  --heuristic-mistakes\n"\
L"                        report value ordering heuristic mistakes after\n"\
L"                        after each solution.  Mistakes are always\n"\
L"                        calculated by the library.\n"\
L"  --expensive-statistics\n"\
L"                        compute and report statistics that may be very\n"\
L"                        time consuming.  This includes all the previous\n"\
L"                        statistics, plus the following:\n"\
L"  --constrainedness\n"\
L"                        compute the initial problem constrainedness.\n"\
L"                        Note that this can be very expensive!\n"\
L"  --average-constrainedness\n"\
L"                        compute and report the average constrainedness\n"\
L"                        at each depth.  Constrainedness is computed as\n"\
L"                                      Sum    log2(1 - tc)\n"\
L"                                      c in C\n"\
L"                                k = - -------------------\n"\
L"                                         Sum    log2(dv)\n"\
L"                                         v in V\n"\
L"                        where tc is the c's tightness and dv is v's\n"\
L"                        domain size.  Note that this is very expensive!\n"\
L"  --average-constraint-tightness\n"\
L"                        compute and report the average constraint\n"\
L"                        tightness at each depth.  Note that this is\n"\
L"                        very expensive!\n"\
L"\n"\
L" Refutation analysis:\n"\
L"\n"\
L"  --ra, --refutation-analysis\n"\
L"                        try to find a better way to refute an insoluble\n"\
L"                        subtree (an optimal way, if possible).\n"\
L"  --ra-rrr=N, --ra-rapid-randomized-restarts=N\n"\
L"                        before starting the refutation analysis for a\n"\
L"                        mistake point, keep trying to obtain a tighter\n"\
L"                        upper bound by re-running the search several\n"\
L"                        times, until executing N successive runs with\n"\
L"                        no decrease in the number of nodes.\n"\
L"  --ra-heuristic=H\n"\
L"                        append 'H' to the list of heuristics to be used\n"\
L"                        in the refutation analysis.  If none given, the\n"\
L"                        heuristics passed with the --heuristic flag\n"\
L"                        will be used instead.\n"\
L"  --ra-ist-heuristic=H\n"\
L"                        append 'H' to the list of heuristics to be used\n"\
L"                        to solve insoluble subtrees in the refutation\n"\
L"                        analysis.  If none given, the heuristics passed\n"\
L"                        with the --heuristic flag will be used.  The\n"\
L"                        shorter refutation size obtained by the\n"\
L"                        refutation analysis will be compared against\n"\
L"                        the size obtained when using the heuristic(s)\n"\
L"                        given here.  Useful for comparing a heuristic\n"\
L"                        with its anti-heuristic.\n"\
L"  --ra-rrr-heuristic=H\n"\
L"                        append 'H' to the list of heuristics to be used\n"\
L"                        in the pre-refutation analysis RRR loop.  If\n"\
L"                        none given, either the actual search heuristics\n"\
L"                        or the insoluble subtree heuristics, whichever\n"\
L"                        specified, will be used.\n"\
L"  --ra-rrr-node-limit-off\n"\
L"                        prevent rapid random restarts from stopping\n"\
L"                        when the number of nodes exceeds the previous\n"\
L"                        shortest, i.e. allow them to complete so that\n"\
L"                        statistics about RRR can be gathered.  Also,\n"\
L"                        if this is given, run a number of restarts\n"\
L"                        exactly equal to that specified by --ra-rrr,\n"\
L"                        rather than running until that many restarts\n"\
L"                        were executed without improvement.\n"\
L"  --ra-time-limit=TL\n"\
L"                        time limit, in seconds, for the refutation\n"\
L"                        analysis of a mistake point.\n"\
L"  --ra-depth-limit[=DL]\n"\
L"                        depth limit for the refutation analysis of\n"\
L"                        a mistake point; if no number is given, the\n"\
L"                        limit is the depth of the initial refutation.\n"\
L"  --ra-flexibility=F\n"\
L"                        the level of flexibility used in enforcing the\n"\
L"                        upper bound on the depth in the iterative\n"\
L"                        deepening loop.  The loop will end as soon as\n"\
L"                        the current depth exceeds the height of the\n"\
L"                        shortest refutation found so far plus 'F'.\n"\
L"                        Recommended value is 1.\n"\
L"  --ra-refutations-limit=RL\n"\
L"                        limit for the number of better refutations to\n"\
L"                        search for (default: unlimited).\n"\
L"  --ra-refutation-size-goal=RSG\n"\
L"                        the refutation size goal (default 1).  The\n"\
L"                        search stops as soon as a refutation of size\n"\
L"                        equal or smaller than RSG is found.\n"\
L"  --ra-look-ahead-level=L\n"\
L"                        the level of look-ahead, in [0..n] (2) for\n"\
L"                        the refutation analysis.\n"\
L"  --ra-no-iterative-deepening\n"\
L"                        no iterative deepening in the refutation\n"\
L"                        analysis; iterate only with a depth limit as\n"\
L"                        given by --ra-depth-limit.\n"\
L"  --ra-initial-reduction=IR\n"\
L"                        the percentage to be substracted from the size\n"\
L"                        of the initial refutation when setting the\n"\
L"                        initial upper bound.\n"\
L"  --ra-reduction=R\n"\
L"                        the percentage to be substracted from the size\n"\
L"                        of the latest refutation when setting the new\n"\
L"                        upper bound.\n"\
L"  --ra-progress-reporting-depth-limit=D\n"\
L"                        the depth past which completion progress is\n"\
L"                        not reported (1).\n"\
L"  --ra-lower-bound-look-ahead-level=D\n"\
L"                        the look-ahead level used during the search\n"\
L"                        for a refutation size lower bound (3).\n"\
L"  --ra-dynamic-upper-bound-threshold=N\n"\
L"                        the number of variables a (sub)problem must\n"\
L"                        contain for the refutation analysis to\n"\
L"                        attempt to obtain tighter upper bounds\n"\
L"                        dynamically by re-searching that subtree.\n"\
L"  --ra-restricted\n"\
L"                        if given, the refutation analysis will be\n"\
L"                        restricted to the variables involved\n"\
L"                        in the corresponding actual refutation.\n"\
L"  --ra-randomly-restricted\n"\
L"                        if given, the refutation analysis will be\n"\
L"                        restricted to a set of variables selected\n"\
L"                        at random, with the size of the set being\n"\
L"                        equal to the number of variables involved\n"\
L"                        in the corresponding actual refutation.\n"\
L"  --ra-caching\n"\
L"                        if given, caching of optimal refutations is\n"\
L"                        turned on in the refutation analysis.\n"\
L"  --ra-optimism=%\n"\
L"                        turn on optimistic during the refutation\n"\
L"                        analysis; the argument is the percentage\n"\
L"                        of work that will NOT be done at each depth.\n"\
L"\n"\
L" Problem specific options:\n"\
L"\n"

#define COMMON_LONG_OPTIONS \
    { "help", 0, 0, CSP_HELP },\
    { "quiet", 0, 0, 'q' },\
    { "statistics", 0, 0, CSP_STATISTICS },\
    { "expensive-statistics", 0, 0, CSP_EXPENSIVE_STATISTICS },\
    { "constrainedness", 0, 0, CSP_CONSTRAINEDNESS },\
    { "average-uninstantiated-variables", 0, 0,\
       CSP_AVERAGE_UNINSTANTIATED_VARIABLES },\
    { "average-modified-variables", 0, 0, CSP_AVERAGE_MODIFIED_VARIABLES },\
    { "average-domain-size", 0, 0, CSP_AVERAGE_DOMAIN_SIZE },\
    { "average-active-constraints", 0, 0, CSP_AVERAGE_ACTIVE_CONSTRAINTS },\
    { "average-variable-degree", 0, 0, CSP_AVERAGE_VARIABLE_DEGREE },\
    { "average-constrainedness", 0, 0, CSP_AVERAGE_CONSTRAINEDNESS },\
    { "average-constraint-density", 0, 0, CSP_AVERAGE_CONSTRAINT_DENSITY },\
    { "average-constraint-tightness", 0, 0,\
      CSP_AVERAGE_CONSTRAINT_TIGHTNESS },\
    { "average-loose-constraints", 0, 0, CSP_AVERAGE_LOOSE_CONSTRAINTS },\
    { "average-leaf-depth", 0, 0, CSP_AVERAGE_LEAF_DEPTH },\
    { "nodes", 0, 0, CSP_NODES },\
    { "leaves", 0, 0, CSP_LEAVES },\
    { "refutation-variables", 0, 0, CSP_REFUTATION_VARIABLES },\
    { "extra-propagation-statistics", 0, 0,\
       CSP_EXTRA_PROPAGATION_STATISTICS },\
    { "variable-selection-counters", 0, 0, CSP_VARIABLE_SELECTION_COUNTERS },\
    { "last-path-selections", 0, 0, CSP_LAST_PATH_SELECTIONS },\
    { "backdoor", 0, 0, CSP_BACKDOOR },\
    { "backtracks", 0, 0, CSP_BACKTRACKS },\
    { "branching-assignments", 0, 0, CSP_BRANCHING_ASSIGNMENTS },\
    { "heuristic-mistakes", 0, 0, CSP_HEURISTIC_MISTAKES },\
    { "ra", 0, 0, CSP_RA },\
    { "refutation-analysis", 0, 0, CSP_RA },\
    { "ra-time-limit", 1, 0, CSP_RA_TIME_LIMIT },\
    { "ra-depth-limit", 2, 0, CSP_RA_DEPTH_LIMIT },\
    { "ra-flexibility", 1, 0, CSP_RA_FLEXIBILITY },\
    { "ra-refutations-limit", 1, 0, CSP_RA_REFUTATIONS_LIMIT },\
    { "ra-refutation-size-goal", 1, 0, CSP_RA_REFUTATION_SIZE_GOAL },\
    { "ra-look-ahead-level", 1, 0, CSP_RA_LOOK_AHEAD_LEVEL },\
    { "ra-no-iterative-deepening", 0, 0, CSP_RA_NO_ITERATIVE_DEEPENING },\
    { "ra-rrr", 1, 0, CSP_RA_RAPID_RANDOMIZED_RESTARTS },\
    { "ra-rapid-randomized-restarts", 1, 0,\
       CSP_RA_RAPID_RANDOMIZED_RESTARTS },\
    { "ra-initial-reduction", 1, 0, CSP_RA_INITIAL_REDUCTION },\
    { "ra-reduction", 1, 0, CSP_RA_REDUCTION },\
    { "ra-progress-reporting-depth-limit", 1, 0,\
       CSP_RA_PROGRESS_REPORTING_DEPTH_LIMIT },\
    { "ra-lower-bound-look-ahead-level", 1, 0,\
       CSP_RA_LOWER_BOUND_LOOK_AHEAD_LEVEL },\
    { "ra-dynamic-upper-bound-threshold", 1, 0,\
       CSP_RA_DYNAMIC_UPPER_BOUND_THRESHOLD },\
    { "ra-restricted", 0, 0, CSP_RA_RESTRICTED },\
    { "ra-randomly-restricted", 0, 0, CSP_RA_RANDOMLY_RESTRICTED },\
    { "ra-caching", 0, 0, CSP_RA_CACHING },\
    { "ra-optimism", 1, 0, CSP_RA_OPTIMISM },\
    { "system-prng", 0, 0, CSP_SYSTEM_PRNG },\
    { "seed", 2, 0, 's' },\
    { "engine-seed", 2, 0, CSP_ENGINE_SEED },\
    { "all", 0, 0, 'a' },\
    { "time-limit", 1, 0, 't' },\
    { "node-limit", 1, 0, CSP_NODE_LIMIT },\
    { "height-limit", 1, 0, CSP_HEIGHT_LIMIT },\
    { "memory", 1, 0, 'm' },\
    { "branching", 1, 0, 'b' },\
    { "filter", 1, 0, 'f' },\
    { "retraction", 1, 0, 'r' },\
    { "heuristic", 1, 0, 'h' },\
    { "ra-ist-heuristic", 1, 0, CSP_RA_IST_HEURISTIC },\
    { "ra-rrr-heuristic", 1, 0, CSP_RA_RRR_HEURISTIC },\
    { "ra-rrr-node-limit-off", 1, 0, CSP_RA_RRR_NODE_LIMIT_OFF },\
    { "ra-heuristic", 1, 0, CSP_RA_HEURISTIC },\
    { "ac2000-ratio", 1, 0, CSP_AC2000_RATIO },\
    { "beep", 1, 0, 'B' },\
    { "predictable", 0, 0, 'p' },\
    { "static-optimism", 1, 0, CSP_STATIC_OPTIMISM },\
    { "dynamic-optimism", 1, 0, CSP_DYNAMIC_OPTIMISM },\
    { "dynamic-optimism-bucketing", 0, 0, CSP_DYNAMIC_OPTIMISM_BUCKETING },\
    { "static-optimism-bucketing", 0, 0, CSP_STATIC_OPTIMISM_BUCKETING },\
    { "second-search-off", 0, 0, CSP_SECOND_SEARCH_OFF },\
    { "greedy", 0, 0, CSP_GREEDY_SINGLETON_INSTANTIATION },\
    { "deactivate-loose-constraints", 0, 0,\
       CSP_DEACTIVATE_LOOSE_CONSTRAINTS },\
    { "log-verbosity-level", 1, 0, 'V' },\
    { "log", 2, 0, 'l' },\
    { "indentation", 0, 0, 'i' },\
    { "fancy", 0, 0, CSP_FANCY },\
    { "verify", 0, 0, CSP_VERIFY },\
    { "consistency-only", 0, 0, CSP_CONSISTENCY_ONLY },\
    { "no-processing", 0, 0, CSP_NO_PROCESSING },\
    { "save-problem", 1, 0, CSP_SAVE_PROBLEM },\
    { "load-problem", 1, 0, CSP_LOAD_PROBLEM },\
    { "save-solutions", 1, 0, CSP_SAVE_SOLUTIONS },\
    { "load-solutions", 1, 0, CSP_LOAD_SOLUTIONS },\
    { "problem-graph", 1, 0, CSP_PROBLEM_GRAPH },\
    { "problem-graph-depth", 1, 0, CSP_PROBLEM_GRAPH_DEPTH },\
    { "search-tree", 1, 0, CSP_SEARCH_TREE },\
    { "search-tree-depth", 1, 0, CSP_SEARCH_TREE_DEPTH },\


#define COMMON_GETOPT_STRING "qen:s::at:m:d:f:r:h:b:pV:l::i"

#define COMMON_OPTIONS_CODE \
    case CSP_HELP:\
        usage();\
        return 0;\
    case 'q':\
        g_options.m_quiet = true;\
        break;\
    case CSP_EXPENSIVE_STATISTICS:\
        g_options.m_constrainedness = true;\
        g_options.m_averageConstrainedness = true;\
        g_options.m_averageConstraintTightness = true;\
    case CSP_STATISTICS:\
        g_options.m_averageUninstantiatedVariables = true;\
        g_options.m_averageModifiedVariables = true;\
        g_options.m_averageDomainSize = true;\
        g_options.m_averageActiveConstraints = true;\
        g_options.m_averageVariableDegree = true;\
        g_options.m_averageConstraintDensity = true;\
        g_options.m_averageLooseConstraints = true;\
        g_options.m_averageLeafDepth = true;\
        g_options.m_nodes = true;\
        g_options.m_leaves = true;\
        g_options.m_refutationVariables = true;\
        g_options.m_extraPropagationStatistics = true;\
        g_options.m_variableSelectionCounters = true;\
        g_options.m_lastPathSelections = true;\
        g_options.m_backdoor = true;\
        g_options.m_backtracks = true;\
        g_options.m_branchingAssignments = true;\
        g_options.m_heuristicMistakes = true;\
        break;\
    case CSP_AVERAGE_UNINSTANTIATED_VARIABLES:\
        g_options.m_averageUninstantiatedVariables = true;\
        break;\
    case CSP_AVERAGE_MODIFIED_VARIABLES:\
        g_options.m_averageModifiedVariables = true;\
        break;\
    case CSP_AVERAGE_DOMAIN_SIZE:\
        g_options.m_averageDomainSize = true;\
        break;\
    case CSP_AVERAGE_ACTIVE_CONSTRAINTS:\
        g_options.m_averageActiveConstraints = true;\
        break;\
    case CSP_AVERAGE_VARIABLE_DEGREE:\
        g_options.m_averageVariableDegree = true;\
        break;\
    case CSP_CONSTRAINEDNESS:\
        g_options.m_constrainedness = true;\
        break;\
    case CSP_AVERAGE_CONSTRAINEDNESS:\
        g_options.m_averageConstrainedness = true;\
        break;\
    case CSP_AVERAGE_CONSTRAINT_DENSITY:\
        g_options.m_averageConstraintDensity = true;\
        break;\
    case CSP_AVERAGE_CONSTRAINT_TIGHTNESS:\
        g_options.m_averageConstraintTightness = true;\
        break;\
    case CSP_AVERAGE_LOOSE_CONSTRAINTS:\
        g_options.m_averageLooseConstraints = true;\
        break;\
    case CSP_AVERAGE_LEAF_DEPTH:\
        g_options.m_averageLeafDepth = true;\
        break;\
    case CSP_NODES:\
        g_options.m_nodes = true;\
        break;\
    case CSP_LEAVES:\
        g_options.m_leaves = true;\
        break;\
    case CSP_REFUTATION_VARIABLES:\
        g_options.m_refutationVariables = true;\
        break;\
    case CSP_EXTRA_PROPAGATION_STATISTICS:\
        g_options.m_extraPropagationStatistics = true;\
        break;\
    case CSP_VARIABLE_SELECTION_COUNTERS:\
        g_options.m_variableSelectionCounters = true;\
        break;\
    case CSP_LAST_PATH_SELECTIONS:\
        g_options.m_lastPathSelections = true;\
        break;\
    case CSP_BACKDOOR:\
        g_options.m_backdoor = true;\
        break;\
    case CSP_BACKTRACKS:\
        g_options.m_backtracks = true;\
        break;\
    case CSP_BRANCHING_ASSIGNMENTS:\
        g_options.m_branchingAssignments = true;\
        break;\
    case CSP_HEURISTIC_MISTAKES:\
        g_options.m_heuristicMistakes = true;\
        break;\
    case CSP_RA:\
        g_options.m_refutationAnalysis = true;\
        g_options.m_lastPathSelections = true;\
        g_options.m_nodes = true;\
        break;\
    case CSP_RA_TIME_LIMIT:\
        g_options.m_raTimeLimit.tv_sec =\
            arg2ul(L"Invalid number of seconds "\
                   L"for the refutation analysis time limit");\
        g_options.m_raTimeLimit.tv_usec = 0;\
        break;\
    case CSP_RA_DEPTH_LIMIT:\
        if (optarg == 0)\
            g_options.m_raDepthLimit = -1;\
        else\
            g_options.m_raDepthLimit =\
                arg2ul(L"Invalid refutation analysis depth limit");\
        break;\
    case CSP_RA_FLEXIBILITY:\
        g_options.m_raFlexibility =\
            arg2ul(L"Invalid refutation analysis flexibility");\
        break;\
    case CSP_RA_REFUTATIONS_LIMIT:\
        g_options.m_raRefutationsLimit =\
            arg2ul(L"Invalid limit on the number of "\
                   L"refutations in the refutation analysis");\
        break;\
    case CSP_RA_REFUTATION_SIZE_GOAL:\
        g_options.m_raRefutationSizeGoal =\
            arg2ul(L"Invalid refutation size goal");\
        break;\
    case CSP_RA_LOOK_AHEAD_LEVEL:\
        {\
            wstring error =\
                L"Invalid refutation analysis look-ahead level; "\
                L"should be greater than 0";\
            g_options.m_raLookAheadLevel = arg2ul(error.c_str());\
            if (g_options.m_raLookAheadLevel < 0)\
            {\
                ILOG(Error, error);\
                exit(13);\
            }\
        }\
        break;\
    case CSP_RA_RAPID_RANDOMIZED_RESTARTS:\
        g_options.m_raRapidRandomizedRestarts =\
            arg2ul(L"Invalid number of rapid randomized restarts");\
        break;\
    case CSP_RA_NO_ITERATIVE_DEEPENING:\
        g_options.m_raIterativeDeepening = false;\
        break;\
    case CSP_RA_INITIAL_REDUCTION:\
        {\
            wstring error =\
                L"Invalid refutation analysis initial reduction; "\
                L"should be in [0-100)";\
            g_options.m_raInitialReduction = arg2d(error.c_str());\
            if (g_options.m_raInitialReduction < 0 ||\
                g_options.m_raInitialReduction >= 100)\
            {\
                ILOG(Error, error);\
                exit(13);\
            }\
        }\
        break;\
    case CSP_RA_REDUCTION:\
        {\
            wstring error =\
                L"Invalid refutation analysis reduction; "\
                L"should be in [0-100)";\
            g_options.m_raReduction = arg2d(error.c_str());\
            if (g_options.m_raReduction < 0 ||\
                g_options.m_raReduction >= 100)\
            {\
                ILOG(Error, error);\
                exit(13);\
            }\
        }\
        break;\
    case CSP_RA_PROGRESS_REPORTING_DEPTH_LIMIT:\
        g_options.m_raProgressReportingDepthLimit =\
            arg2ul(L"Invalid refutation analysis "\
                   L"progress reporting depth limit");\
        break;\
    case CSP_RA_LOWER_BOUND_LOOK_AHEAD_LEVEL:\
        g_options.m_raLowerBoundLookAheadLevel =\
            arg2ul(L"Invalid refutation analysis "\
                   L"lower bound look-ahead level");\
        break;\
    case CSP_RA_DYNAMIC_UPPER_BOUND_THRESHOLD:\
        {\
            wstring error =\
                L"Invalid # of variables for the refutation "\
                L"analysis dynamic upper bound threshold";\
            g_options.m_raDynamicUpperBoundThreshold =\
                arg2ul(error.c_str());\
        }\
        break;\
    case CSP_RA_RESTRICTED:\
        if (g_options.m_raRandomlyRestrictedOptimalRefutations)\
        {\
            ILOG(Error,\
                 L"--ra-restricted and --ra-randomly-restricted "\
                 L"are mutually exclusive");\
        }\
        g_options.m_raRestrictedOptimalRefutations = true;\
        g_options.m_refutationVariables = true;\
        break;\
    case CSP_RA_RANDOMLY_RESTRICTED:\
        if (g_options.m_raRestrictedOptimalRefutations)\
        {\
            ILOG(Error,\
                 L"--ra-restricted and --ra-randomly-restricted "\
                 L"are mutually exclusive");\
        }\
        g_options.m_raRandomlyRestrictedOptimalRefutations = true;\
        g_options.m_refutationVariables = true;\
        break;\
    case CSP_RA_CACHING:\
        g_options.m_raOptimalRefutationCaching = true;\
        break;\
    case CSP_RA_OPTIMISM:\
        {\
            wstring error =\
                L"Invalid optimism percentage for the "\
                L"refutation analysis; should be in [0-100)";\
            g_options.m_raOptimismPercentage = arg2d(error.c_str());\
            if (g_options.m_raOptimismPercentage < 0 ||\
                g_options.m_raOptimismPercentage >= 100)\
            {\
                ILOG(Error, error);\
                exit(13);\
            }\
        }\
        break;\
    case 'n':\
        g_options.m_solutionsRequested =\
            arg2ul(L"Invalid number of solutions");\
        break;\
    case CSP_SYSTEM_PRNG:\
        g_options.m_systemPRNG = true;\
        break;\
    case 's':\
        if (optarg == 0)\
        {\
            g_seed = static_cast<unsigned int>(time(0) * getProcessId());\
        }\
        else\
            g_seed = arg2ul(L"Invalid seed");\
        break;\
    case CSP_ENGINE_SEED:\
        if (optarg == 0)\
        {\
            g_options.m_seed =\
		static_cast<unsigned int>(time(0) * getProcessId());\
        }\
        else\
            g_options.m_seed = arg2ul(L"Invalid engine seed");\
        break;\
    case 'a':\
g_options.m_solutionsRequested = CommonOptions::AllSolutions;\
        break;\
    case 't':\
        g_options.m_timeLimit.tv_sec =\
            arg2ul(L"Invalid number of seconds for the time limit");\
        g_options.m_timeLimit.tv_usec = 0;\
        break;\
    case CSP_NODE_LIMIT:\
        g_options.m_nodeLimit =\
            arg2ul(L"Invalid number of nodes for the node limit");\
        g_options.m_nodes = true;\
        break;\
    case CSP_HEIGHT_LIMIT:\
        g_options.m_heightLimit =\
            arg2ul(L"Invalid height for the height limit");\
        g_options.m_nodes = true;\
        break;\
    case 'm':\
        g_options.m_kilobytes = arg2ul(L"Invalid memory limit");\
        break;\
    case 'b':\
        g_options.addBranching(optarg);\
        break;\
    case 'f':\
        g_options.addFilter(optarg);\
        break;\
    case 'r':\
        if (strcmp(optarg, "chronological") == 0)\
            g_options.m_retraction = RETRACTION_Chronological;\
        else if (strcmp(optarg, "cbj") == 0)\
            g_options.m_retraction = RETRACTION_CBJ;\
        else\
        {\
            CSP_LOG(L"main", Error,\
                    L"Invalid retraction: " << string2wstring(optarg));\
            exit(1);\
        }\
        break;\
    case 'h':\
        {\
            std::wstring name;\
            double quality;\
            double equivalence;\
            std::vector<std::pair<double, double> > intervals;\
            bool analysis;\
            parseHeuristicSpecification(\
                name, quality, equivalence, intervals, analysis);\
            g_options.addHeuristic(\
                name, quality, equivalence, intervals, analysis);\
        }\
        break;\
    case CSP_RA_IST_HEURISTIC:\
        {\
            std::wstring name;\
            double quality;\
            double equivalence;\
            std::vector<std::pair<double, double> > intervals;\
            bool analysis;\
            parseHeuristicSpecification(\
                name, quality, equivalence, intervals, analysis);\
            g_options.raAddIstHeuristic(\
                name, quality, equivalence, intervals);\
        }\
        break;\
    case CSP_RA_RRR_HEURISTIC:\
        {\
            std::wstring name;\
            double quality;\
            double equivalence;\
            std::vector<std::pair<double, double> > intervals;\
            bool analysis;\
            parseHeuristicSpecification(\
                name, quality, equivalence, intervals, analysis);\
            g_options.raAddRrrHeuristic(\
                name, quality, equivalence, intervals);\
        }\
        break;\
    case CSP_RA_RRR_NODE_LIMIT_OFF:\
        g_options.m_raRrrNodeLimit = false;\
        break;\
    case CSP_RA_HEURISTIC:\
        {\
            std::wstring name;\
            double quality;\
            double equivalence;\
            std::vector<std::pair<double, double> > intervals;\
            bool analysis;\
            parseHeuristicSpecification(\
                name, quality, equivalence, intervals, analysis);\
            g_options.raAddHeuristic(\
                name, quality, equivalence, intervals);\
        }\
        break;\
    case CSP_AC2000_RATIO:\
        g_options.m_ac2000Ratio = arg2d(L"Invalid AC2000 ratio");\
        break;\
    case 'p':\
        csp::g_predictable = true;\
        break;\
    case CSP_STATIC_OPTIMISM:\
        {\
            wstring error =\
                L"Invalid static optimism percentage; should be in [0-100)";\
            g_options.m_staticOptimismPercentage = arg2d(error.c_str());\
            if (g_options.m_staticOptimismPercentage < 0 ||\
                g_options.m_staticOptimismPercentage >= 100)\
            {\
                ILOG(Error, error);\
                exit(13);\
            }\
        }\
        break;\
    case CSP_DYNAMIC_OPTIMISM:\
        {\
            wstring error =\
                L"Invalid dynamic optimism percentage; should be in [0-100)";\
            g_options.m_dynamicOptimismPercentage = arg2d(error.c_str());\
            if (g_options.m_dynamicOptimismPercentage < 0 ||\
                g_options.m_dynamicOptimismPercentage >= 100)\
            {\
                ILOG(Error, error);\
                exit(13);\
            }\
        }\
        break;\
    case CSP_STATIC_OPTIMISM_BUCKETING:\
        g_options.m_staticOptimismBucketing = true;\
        break;\
    case CSP_DYNAMIC_OPTIMISM_BUCKETING:\
        g_options.m_dynamicOptimismBucketing = true;\
        break;\
    case CSP_SECOND_SEARCH_OFF:\
        g_options.m_secondSearchOff = true;\
        break;\
    case CSP_GREEDY_SINGLETON_INSTANTIATION:\
        g_options.m_greedySingletonInstantiation = true;\
        break;\
    case CSP_DEACTIVATE_LOOSE_CONSTRAINTS:\
        g_options.m_deactivateLooseConstraints = true;\
        break;\
    case 'B':\
        if (isTeleType(1))\
            g_options.m_beep = arg2ul(L"Invalid number of seconds");\
        else\
            CSP_LOG(L"main", Warning, L"Cannot beep on a non-tty");\
        break;\
    case 'V':\
        if (strcmp(optarg, "info") == 0)\
            csp::Log::setLevel(csp::Info);\
        else if (strcmp(optarg, "error") == 0)\
            csp::Log::setLevel(csp::Error);\
        else if (strcmp(optarg, "warning") == 0)\
            csp::Log::setLevel(csp::Warning);\
        else if (strcmp(optarg, "notice") == 0)\
            csp::Log::setLevel(csp::Notice);\
        else if (strcmp(optarg, "debug0") == 0)\
            csp::Log::setLevel(csp::Debug0);\
        else if (strcmp(optarg, "debug1") == 0)\
            csp::Log::setLevel(csp::Debug1);\
        else if (strcmp(optarg, "debug2") == 0)\
            csp::Log::setLevel(csp::Debug2);\
        else if (strcmp(optarg, "debug") == 0)\
            csp::Log::setLevel(csp::Debug);\
        else\
            CSP_LOG(L"main", Error,\
                    L"Unknown log verbosity level: `" << optarg << L"'");\
        break;\
    case 'l':\
        {\
            if (!optarg || (optarg[0] == '\0'))\
            {\
                csp::Log::registerPattern(L"");\
                break;\
            }\
            vector<std::wstring> v;\
            wstring2container(string2wstring(optarg), inserter(v, v.end()));\
            for_each(v.begin(), v.end(), csp::Log::registerPattern);\
        }\
        break;\
    case 'i':\
        g_options.m_useIndentation = true;\
        break;\
    case CSP_FANCY:\
        g_options.m_fancy = true;\
        break;\
    case CSP_VERIFY:\
        g_options.m_verify = true;\
        break;\
    case CSP_CONSISTENCY_ONLY:\
        g_options.m_consistencyOnly = true;\
        if (g_options.m_noProcessing)\
            CSP_LOG(L"main", Warning,\
                    L"--consistency-only discards --no-processing");\
        break;\
    case CSP_NO_PROCESSING:\
        g_options.m_noProcessing = true;\
        if (g_options.m_consistencyOnly)\
            CSP_LOG(L"main", Warning,\
                    L"--no-processing discards --consistency-only");\
        break;\
    case CSP_SAVE_PROBLEM:\
        g_options.m_problemDestinationFileStem = string2wstring(optarg);\
        break;\
    case CSP_LOAD_PROBLEM:\
        g_options.m_problemSourceFileStem = string2wstring(optarg);\
        break;\
    case CSP_SAVE_SOLUTIONS:\
        g_options.m_solutionsDestinationFileStem = string2wstring(optarg);\
        break;\
    case CSP_LOAD_SOLUTIONS:\
        g_options.m_solutionsSourceFileStem = string2wstring(optarg);\
        break;\
    case CSP_PROBLEM_GRAPH:\
        g_options.m_problemGraphFileStem = string2wstring(optarg);\
        break;\
    case CSP_PROBLEM_GRAPH_DEPTH:\
        g_options.m_problemGraphGenerationDepth =\
            arg2ul(L"Invalid graph depth");\
        break;\
    case CSP_SEARCH_TREE:\
        g_options.m_searchTreeFileStem = string2wstring(optarg);\
        break;\
    case CSP_SEARCH_TREE_DEPTH:\
        g_options.m_searchTreeGenerationDepth =\
            arg2ul(L"Invalid graph depth");\
        break;


#endif // _CSP_EXAMPLES_CommonMain_H

// Local Variables:
// mode: C++
// End:
