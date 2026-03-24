# $Id: Makefile.am,v 1.123 2010/04/17 21:44:00 tudor Exp $

@SMP_MAKE@

EXTRA_DIST =\
	.cvsignore\
	queens_tests.sh\
	queens_wrapper.sh\
	queens_test_heuristics.sh\
        csp_experiment.sh\
	csp_random_experiment2d.sh\
	csp_random_experiment3d.sh\
	csp_cluster_experiment.sh\
        csp_promise_experiment.sh\
	csp_process.sh\
	csp_replot.sh\
	goldilocks-experiment.sh\
	goldilocks-distribution.sh\
	random-model-tests.sh\
	Puzzle.txt\
	QuasiGroup.txt

bin_SCRIPTS =\
	csp_random_experiment2d.sh\
	csp_random_experiment3d.sh\
        csp_experiment.sh\
	csp_promise_experiment.sh\
	csp_cluster_experiment.sh\
	csp_process.sh\
	csp_replot.sh

bin_PROGRAMS =\
	csp_global_constraints\
	csp_queens\
	csp_puzzle\
	csp_monochromatic_grid\
	csp_quasi_group\
	csp_random\
	csp_rlfap\
	csp_sat\
	csp_pdf\
	csp_cdf\
	csp_average\
	csp_count\
	csp_time_converter\
	csp_hill_estimator\
	csp_least_squares_fitting\
	csp_median\
	csp_merge\
	csp_split\
	csp_bezier\
	csp_heatmap\
	csp_sum

noinst_PROGRAMS =\
	csp_arrangements\
	csp_compilation_test

if SPHERES
    noinst_PROGRAMS += csp_spheres
endif

# Queens.
csp_queens_SOURCES =\
	mycsp.h\
	getopt.h\
	getopt.cc\
	getopt1.cc\
	CommonMain.h\
	CommonMain.cc\
	CommonOptions.h\
	CommonOptions.cc\
	Components.h\
	Components.cc\
	Conversions.h\
	Conversions.cc\
	LastPathSelections.h\
	LastPathSelections.cc\
	Print.h\
	Print.cc\
	RefutationAnalyzer.h\
	RefutationAnalyzer.cc\
	Solver.h\
	Solver.cc\
	Types.h\
	Queens.h\
	Queens.cc\
	QueensMain.cc
csp_queens_LDFLAGS = -L../src @STANDALONE@ @STACK_FLAGS@
csp_queens_LDADD = ../src/libcsp-@VERSION@.la

# Random.
csp_random_SOURCES =\
	mycsp.h\
	getopt.h\
	getopt.cc\
	getopt1.cc\
	Checksum.h\
	Checksum.cc\
	CommonMain.h\
	CommonMain.cc\
	CommonOptions.h\
	CommonOptions.cc\
	Components.h\
	Components.cc\
	Conversions.h\
	Conversions.cc\
	LastPathSelections.h\
	LastPathSelections.cc\
	MD5.h\
	MD5.cc\
	Print.h\
	Print.cc\
	RefutationAnalyzer.h\
	RefutationAnalyzer.cc\
	Solver.h\
	Solver.cc\
	Types.h\
	Random.h\
	Random.cc\
	RandomMain.cc
csp_random_LDFLAGS = -L../src @STANDALONE@ @STACK_FLAGS@
csp_random_LDADD = ../src/libcsp-@VERSION@.la

# QuasiGroup.
csp_quasi_group_SOURCES =\
	mycsp.h\
	getopt.h\
	getopt.cc\
	getopt1.cc\
	Checksum.h\
	Checksum.cc\
	CommonMain.h\
	CommonMain.cc\
	CommonOptions.h\
	CommonOptions.cc\
	Components.h\
	Components.cc\
	Conversions.h\
	Conversions.cc\
	LastPathSelections.h\
	LastPathSelections.cc\
	MD5.h\
	MD5.cc\
	Print.h\
	Print.cc\
	RefutationAnalyzer.h\
	RefutationAnalyzer.cc\
	Solver.h\
	Solver.cc\
	Types.h\
	QuasiGroup.h\
	QuasiGroup.cc\
	QuasiGroupMain.cc
csp_quasi_group_LDFLAGS = -L../src @STANDALONE@ @STACK_FLAGS@
csp_quasi_group_LDADD = ../src/libcsp-@VERSION@.la

# Radio Link Frequency Assignment Problem.
csp_rlfap_SOURCES =\
	mycsp.h\
	getopt.h\
	getopt.cc\
	getopt1.cc\
	CommonMain.h\
	CommonMain.cc\
	CommonOptions.h\
	CommonOptions.cc\
	Components.h\
	Components.cc\
	Conversions.h\
	Conversions.cc\
	LastPathSelections.h\
	LastPathSelections.cc\
	Print.h\
	Print.cc\
	RefutationAnalyzer.h\
	RefutationAnalyzer.cc\
	Solver.h\
	Solver.cc\
	Types.h\
	RLFAP.h\
	RLFAP.cc\
	RLFAPMain.cc
csp_rlfap_LDFLAGS = -L../src @STANDALONE@ @STACK_FLAGS@
csp_rlfap_LDADD = ../src/libcsp-@VERSION@.la

# Puzzle.
csp_puzzle_SOURCES =\
	mycsp.h\
	getopt.h\
	getopt.cc\
	getopt1.cc\
	CommonMain.h\
	CommonMain.cc\
	CommonOptions.h\
	CommonOptions.cc\
	Components.h\
	Components.cc\
	Conversions.h\
	Conversions.cc\
	LastPathSelections.h\
	LastPathSelections.cc\
	Print.h\
	Print.cc\
	RefutationAnalyzer.h\
	RefutationAnalyzer.cc\
	Solver.h\
	Solver.cc\
	Types.h\
	Puzzle.h\
	Puzzle.cc\
	PuzzleMain.cc
csp_puzzle_LDFLAGS = -L../src @STANDALONE@ @STACK_FLAGS@
csp_puzzle_LDADD = ../src/libcsp-@VERSION@.la

# Monochromatic Grid.
csp_monochromatic_grid_SOURCES =\
	mycsp.h\
	getopt.h\
	getopt.cc\
	getopt1.cc\
	CommonMain.h\
	CommonMain.cc\
	CommonOptions.h\
	CommonOptions.cc\
	Components.h\
	Components.cc\
	Conversions.h\
	Conversions.cc\
	LastPathSelections.h\
	LastPathSelections.cc\
	Print.h\
	Print.cc\
	RefutationAnalyzer.h\
	RefutationAnalyzer.cc\
	Solver.h\
	Solver.cc\
	Types.h\
	MonochromaticGrid.h\
	MonochromaticGrid.cc\
	MonochromaticGridMain.cc
csp_monochromatic_grid_LDFLAGS = -L../src @STANDALONE@ @STACK_FLAGS@
csp_monochromatic_grid_LDADD = ../src/libcsp-@VERSION@.la

# SAT.
csp_sat_SOURCES =\
	mycsp.h\
	getopt.h\
	getopt.cc\
	getopt1.cc\
	CommonMain.h\
	CommonMain.cc\
	CommonOptions.h\
	CommonOptions.cc\
	Components.h\
	Components.cc\
	Conversions.h\
	Conversions.cc\
	LastPathSelections.h\
	LastPathSelections.cc\
	Print.h\
	Print.cc\
	RefutationAnalyzer.h\
	RefutationAnalyzer.cc\
	Solver.h\
	Solver.cc\
	Types.h\
	SAT.h\
	SAT.cc\
	SATMain.cc
csp_sat_LDFLAGS = -L../src @STANDALONE@ @STACK_FLAGS@
csp_sat_LDADD = ../src/libcsp-@VERSION@.la

# Spheres.
csp_spheres_SOURCES =\
	mycsp.h\
	getopt.h\
	getopt.cc\
	getopt1.cc\
	CommonMain.h\
	CommonMain.cc\
	CommonOptions.h\
	CommonOptions.cc\
	Components.h\
	Components.cc\
	Conversions.h\
	Conversions.cc\
	LastPathSelections.h\
	LastPathSelections.cc\
	Print.h\
	Print.cc\
	RefutationAnalyzer.h\
	RefutationAnalyzer.cc\
	Solver.h\
	Solver.cc\
	Types.h\
	Spheres.h\
	Spheres.cc\
	SpheresMain.cc
csp_spheres_LDFLAGS = -L../src @STANDALONE@ @STACK_FLAGS@
csp_spheres_LDADD = ../src/libcsp-@VERSION@.la /home/tudor/usr/lib/libxml-0.1.0.la

# Global Constraints constraints example.
csp_global_constraints_SOURCES =\
	mycsp.h\
	getopt.h\
	getopt.cc\
	getopt1.cc\
	CommonMain.h\
	CommonMain.cc\
	CommonOptions.h\
	CommonOptions.cc\
	Components.h\
	Components.cc\
	Conversions.h\
	Conversions.cc\
	LastPathSelections.h\
	LastPathSelections.cc\
	Print.h\
	Print.cc\
	RefutationAnalyzer.h\
	RefutationAnalyzer.cc\
	Solver.h\
	Solver.cc\
	Types.h\
	GlobalConstraints.h\
	GlobalConstraints.cc\
	GlobalConstraintsMain.cc
csp_global_constraints_LDFLAGS = -L../src @STANDALONE@ @STACK_FLAGS@
csp_global_constraints_LDADD = ../src/libcsp-@VERSION@.la

# Compilation Test.
csp_compilation_test_SOURCES =\
	CompilationTest.cc
csp_compilation_test_LDFLAGS = -L../src @STANDALONE@ @STACK_FLAGS@
csp_compilation_test_LDADD = ../src/libcsp-@VERSION@.la

# Arrangements.
csp_arrangements_SOURCES =\
	Conversions.h\
	Conversions.cc\
	Arrangements.cc

# Average.
csp_average_SOURCES =\
	Average.cc
csp_average_LDADD = -lstdc++

# Count.
csp_count_SOURCES =\
	Count.cc
csp_count_LDADD = -lstdc++

# PDF.
csp_pdf_SOURCES =\
	PDF.cc
csp_pdf_LDADD = -lstdc++

# CDF.
csp_cdf_SOURCES =\
	CDF.cc
csp_cdf_LDADD = -lstdc++

# TimeConverter.
csp_time_converter_SOURCES =\
	Conversions.h\
	Conversions.cc\
	TimeConverter.cc
csp_time_converter_LDADD = -lstdc++

# HillEstimator.
csp_hill_estimator_SOURCES =\
	HillEstimator.cc
csp_hill_estimator_LDADD = -lstdc++

# LeastSquaresFitting.
csp_least_squares_fitting_SOURCES =\
	LeastSquaresFitting.cc
csp_least_squares_fitting_LDADD = -lstdc++

# Median.
csp_median_SOURCES =\
	Median.cc
csp_median_LDADD = -lstdc++

# Merge.
csp_merge_SOURCES =\
	Conversions.h\
	Conversions.cc\
	Merge.cc
csp_merge_LDADD = -lstdc++

# Split.
csp_split_SOURCES =\
	Split.cc
csp_split_LDADD = -lstdc++

# Sum.
csp_sum_SOURCES =\
	Sum.cc
csp_sum_LDADD = -lstdc++

# Bezier.
csp_bezier_SOURCES =\
	Bezier.cc
csp_bezier_LDADD = -lstdc++

# Heatmap.
csp_heatmap_SOURCES =\
	Heatmap.cc
csp_heatmap_LDADD = -lstdc++

ETAGS_ARGS = --c++ --members *.cc *.h

# Default: -I. -I$(srcdir) -I$(top_builddir).  Add as needed.
# The order is important: build directories should come first.
INCLUDES = -I.. -I../src\
	   -I$(srcdir)/..\
	   -I$(srcdir)/../src\
	   -I/home/tudor/usr/include/xml-0.1.0\
	   @INCLUDES@

# Queens Tests.
DECOMPOSITIONS = test k-way mc nc idc idc-mc lc lc-mc
FILTERS = bc fp ac1 ac3 ac3d ac3x ac8 ac2000 ac2001 #bm ac4
QUEENS = 8 7 6 5 4 3 2 1

tests: btests ftests

btests:\
	test_tests\
	k-way_tests\
	nc_tests\
	mc_tests\
	idc_tests\
	idc-mc_tests\
	lc_tests\
	lc-mc_tests

ftests:\
	bc_tests\
	fp_tests\
	ac1_tests\
	ac3_tests\
	ac3d_tests\
	ac3x_tests\
	ac8_tests\
	ac2000_tests\
	ac2001_tests

short_tests:\
	short_btests\
	short_ftests

short_btests:\
	short_test_tests\
	short_k-way_tests\
	short_nc_tests\
	short_mc_tests\
	short_idc_tests\
	short_idc-mc_tests\
	short_lc_tests\
	short_lc-mc_tests

short_ftests:\
	short_bc_tests\
	short_fp_tests\
	short_ac1_tests\
	short_ac3_tests\
	short_ac3d_tests\
	short_ac3x_tests\
	short_ac8_tests\
	short_ac2000_tests\
	short_ac2001_tests

short_test_tests: short_test_one_solution short_test_all_solutions
short_k-way_tests: short_k-way_one_solution short_k-way_all_solutions
short_mc_tests: short_mc_one_solution short_mc_all_solutions
short_nc_tests: short_nc_one_solution short_nc_all_solutions
short_idc_tests: short_idc_one_solution short_idc_all_solutions
short_idc-mc_tests: short_idc-mc_one_solution short_idc-mc_all_solutions
short_lc_tests: short_lc_one_solution
short_lc-mc_tests: short_lc-mc_one_solution

short_test_one_solution:
	${srcdir}/queens_tests.sh $@;

short_test_all_solutions:
	${srcdir}/queens_tests.sh $@;

short_k-way_one_solution:
	${srcdir}/queens_tests.sh $@;

short_k-way_all_solutions:
	${srcdir}/queens_tests.sh $@;

short_mc_one_solution:
	${srcdir}/queens_tests.sh $@;

short_mc_all_solutions:
	${srcdir}/queens_tests.sh $@;

short_nc_one_solution:
	${srcdir}/queens_tests.sh $@;

short_nc_all_solutions:
	${srcdir}/queens_tests.sh $@;

short_idc_one_solution:
	${srcdir}/queens_tests.sh $@;

short_idc_all_solutions:
	${srcdir}/queens_tests.sh $@;

short_idc-mc_one_solution:
	${srcdir}/queens_tests.sh $@;

short_idc-mc_all_solutions:
	${srcdir}/queens_tests.sh $@;

short_lc_one_solution:
	${srcdir}/queens_tests.sh $@;

short_lc-mc_one_solution:
	${srcdir}/queens_tests.sh $@;

short_bc_tests: short_bc_one_solution short_bc_all_solutions
short_fp_tests: short_fp_one_solution short_fp_all_solutions
short_ac1_tests: short_ac1_one_solution short_ac1_all_solutions
short_ac3_tests: short_ac3_one_solution short_ac3_all_solutions
short_ac3d_tests: short_ac3d_one_solution short_ac3d_all_solutions
short_ac3x_tests: short_ac3x_one_solution short_ac3x_all_solutions
short_ac8_tests: short_ac8_one_solution short_ac8_all_solutions
short_ac2000_tests: short_ac2000_one_solution short_ac2000_all_solutions
short_ac2001_tests: short_ac2001_one_solution short_ac2001_all_solutions

short_bc_one_solution:
	${srcdir}/queens_tests.sh $@;

short_bc_all_solutions:
	${srcdir}/queens_tests.sh $@;

short_fp_one_solution:
	${srcdir}/queens_tests.sh $@;

short_fp_all_solutions:
	${srcdir}/queens_tests.sh $@;

short_ac1_one_solution:
	${srcdir}/queens_tests.sh $@;

short_ac1_all_solutions:
	${srcdir}/queens_tests.sh $@;

short_ac3_one_solution:
	${srcdir}/queens_tests.sh $@;

short_ac3_all_solutions:
	${srcdir}/queens_tests.sh $@;

short_ac3d_one_solution:
	${srcdir}/queens_tests.sh $@;

short_ac3d_all_solutions:
	${srcdir}/queens_tests.sh $@;

short_ac3x_one_solution:
	${srcdir}/queens_tests.sh $@;

short_ac3x_all_solutions:
	${srcdir}/queens_tests.sh $@;

short_ac8_one_solution:
	${srcdir}/queens_tests.sh $@;

short_ac8_all_solutions:
	${srcdir}/queens_tests.sh $@;

short_ac2000_one_solution:
	${srcdir}/queens_tests.sh $@;

short_ac2000_all_solutions:
	${srcdir}/queens_tests.sh $@;

short_ac2001_one_solution:
	${srcdir}/queens_tests.sh $@;

short_ac2001_all_solutions:
	${srcdir}/queens_tests.sh $@;

test_tests: test_one_solution test_all_solutions
k-way_tests: k-way_one_solution k-way_all_solutions
mc_tests: mc_one_solution mc_all_solutions
nc_tests: nc_one_solution nc_all_solutions
idc_tests: idc_one_solution idc_all_solutions
idc-mc_tests: idc-mc_one_solution idc-mc_all_solutions
lc_tests: lc_one_solution
lc-mc_tests: lc-mc_one_solution

test_one_solution:
	${srcdir}/queens_tests.sh $@;

test_all_solutions:
	${srcdir}/queens_tests.sh $@;

k-way_one_solution:
	${srcdir}/queens_tests.sh $@;

k-way_all_solutions:
	${srcdir}/queens_tests.sh $@;

mc_one_solution:
	${srcdir}/queens_tests.sh $@;

mc_all_solutions:
	${srcdir}/queens_tests.sh $@;

nc_one_solution:
	${srcdir}/queens_tests.sh $@;

nc_all_solutions:
	${srcdir}/queens_tests.sh $@;

idc_one_solution:
	${srcdir}/queens_tests.sh $@;

idc_all_solutions:
	${srcdir}/queens_tests.sh $@;

idc-mc_one_solution:
	${srcdir}/queens_tests.sh $@;

idc-mc_all_solutions:
	${srcdir}/queens_tests.sh $@;

lc_one_solution:
	${srcdir}/queens_tests.sh $@;

lc-mc_one_solution:
	${srcdir}/queens_tests.sh $@;

bc_tests: bc_one_solution bc_all_solutions
fp_tests: fp_one_solution fp_all_solutions
ac1_tests: ac1_one_solution ac1_all_solutions
ac3_tests: ac3_one_solution ac3_all_solutions
ac3d_tests: ac3d_one_solution ac3d_all_solutions
ac3x_tests: ac3x_one_solution ac3x_all_solutions
ac8_tests: ac8_one_solution ac8_all_solutions
ac2000_tests: ac2000_one_solution ac2000_all_solutions
ac2001_tests: ac2001_one_solution ac2001_all_solutions

bc_one_solution:
	${srcdir}/queens_tests.sh $@;

bc_all_solutions:
	${srcdir}/queens_tests.sh $@;

fp_one_solution:
	${srcdir}/queens_tests.sh $@;

fp_all_solutions:
	${srcdir}/queens_tests.sh $@;

ac1_one_solution:
	${srcdir}/queens_tests.sh $@;

ac1_all_solutions:
	${srcdir}/queens_tests.sh $@;

ac3_one_solution:
	${srcdir}/queens_tests.sh $@;

ac3_all_solutions:
	${srcdir}/queens_tests.sh $@;

ac3d_one_solution:
	${srcdir}/queens_tests.sh $@;

ac3d_all_solutions:
	${srcdir}/queens_tests.sh $@;

ac3x_one_solution:
	${srcdir}/queens_tests.sh $@;

ac3x_all_solutions:
	${srcdir}/queens_tests.sh $@;

ac8_one_solution:
	${srcdir}/queens_tests.sh $@;

ac8_all_solutions:
	${srcdir}/queens_tests.sh $@;

ac2000_one_solution:
	${srcdir}/queens_tests.sh $@;

ac2000_all_solutions:
	${srcdir}/queens_tests.sh $@;

ac2001_one_solution:
	${srcdir}/queens_tests.sh $@;

ac2001_all_solutions:
	${srcdir}/queens_tests.sh $@;

# Include the experiments and rlfap subdirectories in the distribution.
# Don't include the CVS directories.
dist-hook:
	cp -r $(srcdir)/experiments $(distdir);
	cp -r $(srcdir)/rlfap $(distdir);
	cp -r $(srcdir)/spheres $(distdir);
	rm -rf `find $(distdir)/experiments -name CVS -print`;
	rm -rf `find $(distdir)/rlfap -name CVS -print`;

# Support for GCC 3.4 precompiled headers.
%.h.gch: %.h
	rm -f $@;
	$(CXX) $(CXXFLAGS) -Wno-invalid-pch -I. -I.. $(INCLUDES) $< -o $@ ||\
	    rm -f $@;

pch: mycsp.h.gch

.PHONY: pch
