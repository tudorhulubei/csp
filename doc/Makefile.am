# $Id: Makefile.am,v 1.125 2009/01/20 05:05:46 tudor Exp $

@SMP_MAKE@

infodir = $(prefix)/share/info

EXTRA_DIST =\
	.cvsignore\
	README\
	csp.doxygen\
	csp.dir\
	goldilocks-cp.ppt\
	goldilocks.txt\
	ra.tex\
	ra.bib\
	algorithm2e.sty\
	algorithm2e.tex\
	algorithm2e_ex01.tex\
	algorithm2e_ex02.tex\
	algorithm2e_ex03.tex\
	algorithm2e_ex04.tex\
	algorithm2e_ex05.tex\
	algorithm2e_ex06.tex\
	algorithm2e_ex07.tex\
	algorithm2e_exfor.tex\
	algorithm2e_exrepeat.tex\
	algorithm2e_exswitch.tex\
	MainPage.txt\
	or4csps.odp\
	ijcai-2005-abstract.ppt\
	ijcai-2005-abstract.pdf\
	refutation-height-upper-bound.graffle\
	puzzle-8-search-tree.dot\
	puzzle-8-search-tree.graffle\
	puzzle-8-problem.graffle\
	puzzle-8-solution.graffle\
	queens-6-complete-search-tree.dot\
	queens-6-complete-search-tree.graffle\
	queens-5-board.graffle.tar.gz\
	queens-8-board.graffle.tar.gz\
	queens-worst-case-st.dot\
	queens-worst-case-mistake2-st.graffle\
	queens-unrestricted-st.dot\
	queens-unrestricted-st.graffle\
	queens-unrestricted-optimal-mistake2-st.dot\
	queens-unrestricted-optimal-mistake2-st.graffle\
	queens-restricted-optimal-mistake2-st.dot\
	queens-restricted-optimal-mistake2-st.graffle\
	binary-branching.graffle\
	k-way-branching.graffle\
	graph-coloring-problem.graffle\
	graph-coloring-problem-st-bc.graffle\
	graph-coloring-problem-st-fc.graffle\
	rlfap-pg.dot\
	rlfap-tiny-pg.dot\
	rlfap-tiny-pg.graffle\
	rlfap.graffle\
	ucc-commands.tex\
	ucc-thesis.cls\
	tocnatbibind.sty\
	Crest.ps\
	Crest.pdf\
        shhtb.odp\
	images/ra/*.pdf

AUXFILES =\
	Crest.ps\
	Crest.pdf\
	bibliography.bib\
	ra.bib\
	algorithm2e.sty\
	algorithm2e_ex01.tex\
	algorithm2e_ex02.tex\
	algorithm2e_ex03.tex\
	algorithm2e_ex04.tex\
	algorithm2e_ex05.tex\
	algorithm2e_ex06.tex\
	algorithm2e_ex07.tex\
	algorithm2e_exfor.tex\
	algorithm2e_exrepeat.tex\
	algorithm2e_exswitch.tex\
	aaai.bst\
	aaai.sty\
	llncsdoc.sty\
	llncs.cls\
	ucc-commands.tex\
	ucc-thesis.cls\
	named.bst\
	ijcai05.sty\
	a0poster.cls\
	a0size.sty\
	tocnatbibind.sty\
	goldilocks-cp.bib\
	goldilocks-ws.bib\
	images/experiment3d-15x10-time-median.ps\
	images/experiment2d-15x10-d0.95-time-median.ps\
	images/goldilocks/peak.ps\
	images/goldilocks/local.fig\
	images/goldilocks/local.eps\
	images/goldilocks/example.fig\
	images/goldilocks/example.eps\
	images/goldilocks/data-r0.05-t0.00-d0.0000.ps\
	images/goldilocks/data-r0.05-t0.25-d0.0000.ps\
	images/goldilocks/data-r0.10-t0.25-d0.0000.ps\
	images/goldilocks/data-r0.10-t0.25-d0.0550.ps\
	images/goldilocks/data-r0.10-t0.25-d0.0651.ps\
	images/or4csps/random-random-domdeg.ps\
	images/or4csps/random-brelaz-domdeg-degree-domain.ps\
	images/or4csps/random-heuristics-ratio-cdf.ps\
	images/or4csps/rlfap-random-domdeg.ps\
	images/or4csps/rlfap-brelaz-domdeg-degree-domain.ps\
	images/or4csps/rlfap-heuristics-ratio-cdf.ps\
	images/or4csps/rlfap-heuristics-actual-optimal-cdf.ps\
	images/or4csps/heuristics-onir-average.ps\
	images/or4csps/anti-heuristics-onir-average.ps\
	images/shhtb/all-cdf.ps\
	images/shhtb/domwdeg-backtracks-cdf.ps\
	images/shhtb/random-backtracks-cdf.ps\
	images/shhtb/min-conflicts-cdf.ps\
	images/shhtb/random-cdf.ps\
	images/shhtb/random-pdf-actual.ps\
	images/shhtb/min-conflicts-pdf-actual.ps\
	images/shhtb/min-domdeg-pdf-actual.ps\
	images/shhtb/min-domwdeg-pdf-actual.ps\
	images/shhtb/qwh-20-actual-size-cdf.ps\
	images/fabscs/qwh-10-actual-size-mistakes-average.ps\
	images/fabscs/qwh-10-depth-actual-size-count-heatmap.ps\
	images/fabscs/qwh-10-depth-actual-size-effort-heatmap.ps\
	images/fabscs/qwh-10-mistakes.ps\
	images/fabscs/qwh-10-survival-function.ps\
	images/fabscs/random-150x10-actual-size-mistakes-average.ps\
	images/fabscs/random-150x10-mistakes.ps\
	images/fabscs/random-17x8-actual-size-mistakes-average.ps\
	images/fabscs/random-17x8-depth-actual-size-count-heatmap.ps\
	images/fabscs/random-17x8-depth-actual-size-effort-heatmap.ps\
	images/fabscs/random-17x8-mistakes.ps\
	images/fabscs/random-17x8-survival-function.ps\
	images/fabscs/random-30x10-actual-size-mistakes-average.ps\
	images/fabscs/random-30x10-mistakes.ps\
	images/fabscs/random-30x10-sparse-mistakes.ps\
	images/fabscs/random-30x10-sparse-actual-size.ps\
	images/fabscs/random-30x10-sparse-depth-mistakes-heatmaps.ps\
	images/fabscs/random-30x10-sparse-mp-depth-actual-size-effort-heatmap.ps\
	images/fabscs/random-30x10-mp-depth-actual-size-heatmaps.ps\
	images/fabscs/random-qwh-survival-function-comparison.ps\
	images/fabscs/random-30x10-depth-mistakes-heatmaps.ps\
	images/fabscs/rlfap-tiny-actual-size-mistakes-average.ps\
	images/fabscs-aaai/qwh-10-actual-size-mistakes-average.ps\
	images/fabscs-aaai/qwh-10-depth-actual-size-count-heatmap.ps\
	images/fabscs-aaai/qwh-10-depth-actual-size-effort-heatmap.ps\
	images/fabscs-aaai/qwh-10-mistakes.ps\
	images/fabscs-aaai/qwh-10-survival-function.ps\
	images/fabscs-aaai/random-150x10-actual-size-mistakes-average.ps\
	images/fabscs-aaai/random-150x10-mistakes.ps\
	images/fabscs-aaai/random-17x8-actual-size-mistakes-average.ps\
	images/fabscs-aaai/random-17x8-depth-actual-size-count-heatmap.ps\
	images/fabscs-aaai/random-17x8-depth-actual-size-effort-heatmap.ps\
	images/fabscs-aaai/random-17x8-mistakes.ps\
	images/fabscs-aaai/random-17x8-survival-function.ps\
	images/fabscs-aaai/random-30x10-actual-size-mistakes-average.ps\
	images/fabscs-aaai/random-30x10-mistakes.ps\
	images/fabscs-aaai/random-30x10-sparse-mistakes.ps\
	images/fabscs-aaai/random-30x10-sparse-actual-size.ps\
	images/fabscs-aaai/random-30x10-sparse-depth-mistakes-heatmaps.ps\
	images/fabscs-aaai/random-30x10-sparse-mp-depth-actual-size-effort-heatmap.ps\
	images/fabscs-aaai/random-30x10-mp-depth-actual-size-heatmaps.ps\
	images/fabscs-aaai/random-qwh-survival-function-comparison.ps\
	images/fabscs-aaai/random-30x10-depth-mistakes-heatmaps.ps\
	images/fabscs-aaai/rlfap-tiny-actual-size-mistakes-average.ps\
	images/fabscs-ijcai/qwh-10-actual-size-mistakes-average.ps\
	images/fabscs-ijcai/qwh-10-depth-actual-size-count-heatmap.ps\
	images/fabscs-ijcai/qwh-10-depth-actual-size-effort-heatmap.ps\
	images/fabscs-ijcai/qwh-10-mistakes.ps\
	images/fabscs-ijcai/qwh-10-survival-function.ps\
	images/fabscs-ijcai/random-150x10-actual-size-mistakes-average.ps\
	images/fabscs-ijcai/random-150x10-mistakes.ps\
	images/fabscs-ijcai/random-17x8-actual-size-mistakes-average.ps\
	images/fabscs-ijcai/random-17x8-depth-actual-size-count-heatmap.ps\
	images/fabscs-ijcai/random-17x8-depth-actual-size-effort-heatmap.ps\
	images/fabscs-ijcai/random-17x8-mistakes.ps\
	images/fabscs-ijcai/random-17x8-survival-function.ps\
	images/fabscs-ijcai/random-30x10-actual-size-mistakes-average.ps\
	images/fabscs-ijcai/random-30x10-mistakes.ps\
	images/fabscs-ijcai/random-30x10-sparse-mistakes.ps\
	images/fabscs-ijcai/random-30x10-sparse-actual-size.ps\
	images/fabscs-ijcai/random-30x10-sparse-depth-mistakes-heatmaps.ps\
	images/fabscs-ijcai/random-30x10-sparse-mp-depth-actual-size-effort-heatmap.ps\
	images/fabscs-ijcai/random-30x10-mp-depth-actual-size-heatmaps.ps\
	images/fabscs-ijcai/random-qwh-survival-function-comparison.ps\
	images/fabscs-ijcai/random-30x10-depth-mistakes-heatmaps.ps\
	images/fabscs-ijcai/rlfap-tiny-actual-size-mistakes-average.ps\
	images/fabscs-short/qwh-10-actual-size-mistakes-average.ps\
	images/fabscs-short/qwh-10-depth-actual-size-count-heatmap.ps\
	images/fabscs-short/qwh-10-depth-actual-size-effort-heatmap.ps\
	images/fabscs-short/qwh-10-mistakes.ps\
	images/fabscs-short/qwh-10-survival-function.ps\
	images/fabscs-short/random-150x10-actual-size-mistakes-average.ps\
	images/fabscs-short/random-150x10-mistakes.ps\
	images/fabscs-short/random-17x8-actual-size-mistakes-average.ps\
	images/fabscs-short/random-17x8-depth-actual-size-count-heatmap.ps\
	images/fabscs-short/random-17x8-depth-actual-size-effort-heatmap.ps\
	images/fabscs-short/random-17x8-mistakes.ps\
	images/fabscs-short/random-17x8-survival-function.ps\
	images/fabscs-short/random-30x10-actual-size-mistakes-average.ps\
	images/fabscs-short/random-30x10-mistakes.ps\
	images/fabscs-short/random-30x10-sparse-mistakes.ps\
	images/fabscs-short/random-30x10-sparse-actual-size.ps\
	images/fabscs-short/random-30x10-sparse-depth-mistakes-heatmaps.ps\
	images/fabscs-short/random-30x10-sparse-mp-depth-actual-size-effort-heatmap.ps\
	images/fabscs-short/random-30x10-mp-depth-actual-size-heatmaps.ps\
	images/fabscs-short/random-qwh-survival-function-comparison.ps\
	images/fabscs-short/random-30x10-depth-mistakes-heatmaps.ps\
	images/fabscs-short/rlfap-tiny-actual-size-mistakes-average.ps\
	images/fabscs-poster/qwh-10-actual-size-mistakes-average.ps\
	images/fabscs-poster/qwh-10-depth-actual-size-count-heatmap.ps\
	images/fabscs-poster/qwh-10-depth-actual-size-effort-heatmap.ps\
	images/fabscs-poster/qwh-10-mistakes.ps\
	images/fabscs-poster/qwh-10-survival-function.ps\
	images/fabscs-poster/random-150x10-actual-size-mistakes-average.ps\
	images/fabscs-poster/random-150x10-mistakes.ps\
	images/fabscs-poster/random-17x8-actual-size-mistakes-average.ps\
	images/fabscs-poster/random-17x8-depth-actual-size-count-heatmap.ps\
	images/fabscs-poster/random-17x8-depth-actual-size-effort-heatmap.ps\
	images/fabscs-poster/random-17x8-mistakes.ps\
	images/fabscs-poster/random-17x8-survival-function.ps\
	images/fabscs-poster/random-30x10-actual-size-mistakes-average.ps\
	images/fabscs-poster/random-30x10-mistakes.ps\
	images/fabscs-poster/random-30x10-sparse-mistakes.ps\
	images/fabscs-poster/random-30x10-sparse-actual-size.ps\
	images/fabscs-poster/random-30x10-sparse-depth-mistakes-heatmaps.ps\
	images/fabscs-poster/random-30x10-sparse-mp-depth-actual-size-effort-heatmap.ps\
	images/fabscs-poster/random-30x10-mp-depth-actual-size-heatmaps.ps\
	images/fabscs-poster/random-qwh-survival-function-comparison.ps\
	images/fabscs-poster/random-30x10-depth-mistakes-heatmaps.ps\
	images/fabscs-poster/rlfap-tiny-actual-size-mistakes-average.ps\
	images/htrdhmor/quasi-optimal-actual-value-hybrid-0-vs-8.ps\
	images/htrdhmor/quasi-optimal-actual-variable-hybrid-0-vs-8.ps\
	images/htrdhmor/quasi-optimal-actual.ps\
	images/htrdhmor/quasi-optimal-proximity-hybrid-0-vs-8.ps\
	images/htrdhmor/quasi-optimal-shorter.ps\
	images/htrdhmor/restricted-variables.ps\
	images/htrdhmor/restricted.ps\
	images/htrdhmor-ijcai/quasi-optimal-actual-value-hybrid-0-vs-8.ps\
	images/htrdhmor-ijcai/quasi-optimal-actual-variable-hybrid-0-vs-8.ps\
	images/htrdhmor-ijcai/quasi-optimal-actual.ps\
	images/htrdhmor-ijcai/quasi-optimal-proximity-hybrid-0-vs-8.ps\
	images/htrdhmor-ijcai/quasi-optimal-shorter.ps\
	images/htrdhmor-ijcai/restricted-variables.ps\
	images/htrdhmor-ijcai/restricted.ps\
	images/htrdhmor-short/quasi-optimal-actual-value-hybrid-0-vs-8.ps\
	images/htrdhmor-short/quasi-optimal-actual-variable-hybrid-0-vs-8.ps\
	images/htrdhmor-short/quasi-optimal-actual-corners.ps\
	images/htrdhmor-short/quasi-optimal-proximity-hybrid-0-vs-8.ps\
	images/htrdhmor-short/quasi-optimal-shorter-corners.ps\
	images/htrdhmor-short/restricted-variables-corners.ps\
	images/htrdhmor-short/restricted-corners.ps\
	images/htrdhmor-poster/quasi-optimal-actual-value-hybrid-0-vs-8.ps\
	images/htrdhmor-poster/quasi-optimal-actual-variable-hybrid-0-vs-8.ps\
	images/htrdhmor-poster/quasi-optimal-actual-corners.ps\
	images/htrdhmor-poster/quasi-optimal-proximity-hybrid-0-vs-8.ps\
	images/htrdhmor-poster/quasi-optimal-shorter-corners.ps\
	images/htrdhmor-poster/restricted-variables-corners.ps\
	images/htrdhmor-poster/restricted-corners.ps\
        images/ra/graph-coloring-problem.pdf\
        images/ra/graph-coloring-problem-st-bc.pdf\
        images/ra/graph-coloring-problem-st-fc.pdf\
        images/ra/normal-vs-heavy-tailed.pdf\
        images/ra/binary-branching.pdf\
        images/ra/k-way-branching.pdf\
        images/ra/puzzle-8-problem.pdf\
        images/ra/puzzle-8-search-tree.pdf\
        images/ra/puzzle-8-solution.pdf\
        images/ra/queens-6-complete-search-tree.pdf\
        images/ra/queens-5-board.pdf\
        images/ra/queens-8-board.pdf\
        images/ra/queens-20-min-domwdeg-msann.pdf\
        images/ra/queens-20-random-msann.pdf\
        images/ra/queens-20-heuristics-ratio-cdf.pdf\
        images/ra/queens-20-anti-heuristics-ratio-cdf.pdf\
        images/ra/queens-20-anti-heuristics-ist-ratio-cdf.pdf\
        images/ra/queens-20-restricted-variables-heatmap-min-domwdeg.pdf\
        images/ra/queens-20-participating-variables-heatmap-min-domwdeg.pdf\
	images/ra/queens-unrestricted-st.pdf\
	images/ra/queens-unrestricted-optimal-mistake2-st.pdf\
	images/ra/queens-restricted-optimal-mistake2-st.pdf\
	images/ra/queens-worst-case-mistake2-st.pdf\
        images/ra/qwh-10-actual-size-var-oh-pdf.pdf\
        images/ra/qwh-10-actual-size-val-oh-pdf.pdf\
        images/ra/qwh-10-min-conflicts-actual-size-cdf.pdf\
        images/ra/qwh-10-random-actual-size-cdf.pdf\
        images/ra/qwh-10-size-cdf.pdf\
        images/ra/qwh-10-actual-size-mistakes-average.pdf\
        images/ra/qwh-10-actual-size-cdf.pdf\
        images/ra/qwh-10-depth-actual-size-count-heatmap.pdf\
        images/ra/qwh-10-depth-actual-size-effort-heatmap.pdf\
        images/ra/qwh-10-mistakes.pdf\
        images/ra/qwh-10-restricted.pdf\
        images/ra/qwh-10-restricted-variables.pdf\
        images/ra/qwh-10-restricted-variables-heatmap.pdf\
        images/ra/qwh-10-unrestricted-actual-size-cdf-value-hybrid-0-vs-8.pdf\
        images/ra/qwh-10-unrestricted-actual-size-cdf-variable-hybrid-0-vs-8.pdf\
        images/ra/qwh-10-unrestricted-proximity-hybrid-0-vs-8.pdf\
        images/ra/qwh-10-unrestricted-actual-size-cdf.pdf\
        images/ra/qwh-10-unrestricted-shorter-size-cdf.pdf\
        images/ra/qwh-10-participating-variables-heatmap-best-0.pdf\
        images/ra/qwh-10-participating-variables-heatmap-best-8.pdf\
        images/ra/qwh-20-actual-size-cdf.pdf\
	images/ra/random-15x10-3D-nodes-average.pdf\
        images/ra/random-15x10-D0.9-heuristics-onir-average.pdf\
        images/ra/random-15x10-D0.9-anti-heuristics-onir-average.pdf\
        images/ra/random-15x10-D0.9-anti-heuristics-ist-onir-average.pdf\
        images/ra/random-15x10-T0.31-heuristics-onir-average.pdf\
        images/ra/random-15x10-T0.31-anti-heuristics-onir-average.pdf\
        images/ra/random-15x10-T0.31-anti-heuristics-ist-onir-average.pdf\
        images/ra/random-15x10-D0.9-heuristics-ratio-cdf.pdf\
        images/ra/random-15x10-D0.9-anti-heuristics-ratio-cdf.pdf\
        images/ra/random-15x10-D0.9-anti-heuristics-ist-ratio-cdf.pdf\
        images/ra/random-15x10-min-domwdeg-msann.pdf\
        images/ra/random-15x10-random-msann.pdf\
        images/ra/random-150x10-mistakes.pdf\
        images/ra/random-17x8-qwh-10-cdf-comparison.pdf\
        images/ra/random-17x8-actual-size-cdf.pdf\
        images/ra/random-17x8-actual-size-mistakes-average.pdf\
        images/ra/random-17x8-random-nodes-cdf.pdf\
        images/ra/random-17x8-min-domwdeg-nodes-cdf.pdf\
        images/ra/random-17x8-depth-actual-size-count-heatmap.pdf\
        images/ra/random-17x8-depth-actual-size-effort-heatmap.pdf\
        images/ra/random-30x10-sparse-actual-size-cdf.pdf\
	images/ra/random-30x10-sparse-depth-mistakes-heatmaps.pdf\
        images/ra/random-30x10-sparse-mistakes-pdf.pdf\
        images/ra/random-30x10-sparse-mp-depth-actual-size-effort-heatmap.pdf\
        images/ra/rlfap-heuristics-ratio-cdf.pdf\
        images/ra/rlfap-heuristics-actual-cdf.pdf\
        images/ra/rlfap-heuristics-shorter-cdf.pdf\
	images/ra/rlfap-min-domwdeg-msann.pdf\
	images/ra/rlfap-random-msann.pdf\
	images/ra/rlfap-pg.pdf\
	images/ra/rlfap-tiny-pg.pdf\
	images/ra/rlfap.pdf\
	images/ra/spheres-unrestricted-overall.pdf\
	images/ra/spheres-unrestricted-mistakes.pdf\
	images/ra/spheres-restricted-overall.pdf\
	images/ra/spheres-restricted-mistakes.pdf\
        images/ra/spheres-restricted-variables-heatmap-min-domwdeg.pdf\
        images/ra/spheres-participating-variables-heatmap-min-domwdeg.pdf\
	images/ra/spheres-msann.pdf\
        images/ra/spheres-depth-actual-size-count-heatmap.pdf\
        images/ra/spheres-depth-actual-size-effort-heatmap.pdf\
	images/ra/refutation-height-upper-bound.pdf


CLEANFILES =\
	csp.info *.log *.aux *.out *.tmp *.dvi *.blg *.bbl *.idx *.toc *.lot *.lof\
	stamp-vti auto/* latex/* html/*\
	goldilocks-cp.ps\
	goldilocks-cp.pdf\
	goldilocks-ws.ps\
	goldilocks-ws.pdf\
	goldilocks-aiedam.ps\
	goldilocks-aiedam.pdf\
	goldilocks-oracle.ps\
	goldilocks-oracle.pdf\
	or4csps.ps\
	or4csps.pdf\
	shhtb-short.ps\
	shhtb-short.pdf\
	shhtb.ps\
	shhtb.pdf\
	shhtb-cj.ps\
	shhtb-cj.pdf\
	fabscs.ps\
	fabscs.pdf\
	fabscs-aaai.ps\
	fabscs-aaai.pdf\
	fabscs-ijcai.ps\
	fabscs-ijcai.pdf\
	fabscs-short.ps\
	fabscs-short.pdf\
	fabscs-poster.ps\
	fabscs-poster.pdf\
	htrdhmor.ps\
	htrdhmor.pdf\
	htrdhmor-ijcai.ps\
	htrdhmor-ijcai.pdf\
	htrdhmor-short.ps\
	htrdhmor-short.pdf\
	htrdhmor-poster.ps\
	htrdhmor-poster.pdf\
	ra.ps\
	ra.pdf\
	algorithm2e.ps\
	algorithm2e.pdf\
	queens-unrestricted-st.ps\
	queens-unrestricted-optimal-mistake2-st.ps\
	queens-restricted-optimal-mistake2-st.ps

MAINTAINERCLEANFILES +=\
	mdate-sh texinfo.tex

#dvi: links\
#     goldilocks-cp.dvi\
#     goldilocks-ws.dvi\
#     goldilocks-aiedam.dvi\
#     goldilocks-oracle.dvi\
#     or4csps.dvi\
#     shhtb-short.dvi\
#     shhtb.dvi\
#     shhtb-cj.dvi\
#     fabscs.dvi\
#     fabscs-aaai.dvi\
#     fabscs-ijcai.dvi\
#     fabscs-short.dvi\
#     fabscs-poster.dvi\
#     htrdhmor.dvi\
#     htrdhmor-ijcai.dvi\
#     htrdhmor-short.dvi\
#     htrdhmor-poster.dvi\
#     ra.dvi\
#     algorithm2e.dvi
#
#ps: links\
#    goldilocks-cp.ps\
#    goldilocks-ws.ps\
#    goldilocks-aiedam.ps\
#    goldilocks-oracle.ps\
#    or4csps.ps\
#    shhtb-short.ps\
#    shhtb.ps\
#    shhtb-cj.ps\
#    fabscs.ps\
#    fabscs-aaai.ps\
#    fabscs-ijcai.ps\
#    fabscs-short.ps\
#    fabscs-poster.ps\
#    htrdhmor.ps\
#    htrdhmor-ijcai.ps\
#    htrdhmor-short.ps\
#    htrdhmor-poster.ps\
#    ra.ps\
#    algorithm2e.ps

pdf: links\
     goldilocks-cp.pdf\
     goldilocks-ws.pdf\
     goldilocks-aiedam.pdf\
     goldilocks-oracle.pdf\
     or4csps.pdf\
     shhtb-short.pdf\
     shhtb.pdf\
     shhtb-cj.pdf\
     fabscs.pdf\
     fabscs-aaai.pdf\
     fabscs-ijcai.pdf\
     fabscs-short.pdf\
     fabscs-poster.pdf\
     htrdhmor.pdf\
     htrdhmor-ijcai.pdf\
     htrdhmor-short.pdf\
     htrdhmor-poster.pdf\
     ra.pdf\
     algorithm2e.pdf

doc: pdf

links:
#	Ugly hack.
	-mkdir -p "images/goldilocks";\
	mkdir -p "images/or4csps";\
	mkdir -p "images/shhtb";\
	mkdir -p "images/fabscs";\
	mkdir -p "images/fabscs-aaai";\
	mkdir -p "images/fabscs-ijcai";\
	mkdir -p "images/fabscs-short";\
	mkdir -p "images/fabscs-poster";\
	mkdir -p "images/htrdhmor";\
	mkdir -p "images/htrdhmor-ijcai";\
	mkdir -p "images/htrdhmor-short";\
	mkdir -p "images/htrdhmor-poster";\
	mkdir -p "images/ra";\
	abssrcdir=`cd $(srcdir) >/dev/null 2>&1 && pwd && cd - >/dev/null 2>&1`;\
	for file in $(SRCFILES) $(AUXFILES); do\
	    if ! test -f $${file}; then\
		ln -s $${abssrcdir}/$${file} $${file};\
	    fi;\
            link=`echo $${file} | sed 's/\.\([0-9]\)/_\1/g'`;\
            if ! test -f $${link}; then\
                ln -s `basename $${file}` $${link} >/dev/null 2>&1;\
            fi;\
	done;
	make queens-unrestricted-st.ps;
	make queens-unrestricted-optimal-mistake2-st.ps;
	make queens-restricted-optimal-mistake2-st.ps;

.tex.pdf:
#	The non-hack part... :-)
	(latex $< 2>&1 | tee $(<:.tex=.tmp);\
	 bibtex `basename $(<:.tex=)` || /bin/true;\
	 runs=0;\
	 while [ $${runs} -lt 10 ]; do\
	    egrep "undefined references\\\|get cross-references"\
		$(<:.tex=.tmp);\
	    if test $$? -ne 0; then\
		egrep 'Citation.*undefined' $(<:.tex=.tmp);\
		if test $$? -ne 0; then break; fi;\
	    fi;\
	    latex $< 2>&1 | tee $(<:.tex=.tmp);\
	    bibtex $(<:.tex=) || /bin/true;\
	    runs=`expr $${runs} + 1`;\
	 done)
	rm -f $(<:.tex=.tmp);

.dvi.ps:
	(echo "$@" | grep poster;\
	     if [ "$$?" -eq 0 ]; then\
		dvips -Pps a0 -t landscape -t landscape -o $@ $<;\
	     else\
		dvips -Pps -t a4 -o $@ $<;\
	     fi;)

.ps.pdf:
	ps2pdf $<;

.dot.ps:
	dot $< -Tps -o $@;

.ps.eps:
	ps2epsi $< $@;

latex:
	(cat $(srcdir)/csp.doxygen; echo "PROJECT_NUMBER=@VERSION@") | doxygen -;
	cd latex && (latex refman.tex && latex refman.tex && latex refman.tex);
	cd latex && dvips refman.dvi -o refman.ps;
	cd latex && dvipdf refman.dvi refman.pdf;

html:
	(cat $(srcdir)/csp.doxygen; echo "PROJECT_NUMBER=@VERSION@") | doxygen -;

clean-local:
	rm -rf auto latex html;

distclean-local:
	rm -rf auto latex html;

maintainer-clean-local:
	rm -rf auto latex html;

.PHONY: info dvi ps pdf latex html doc eps
