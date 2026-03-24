for value_oh in max-conflicts random min-conflicts; do
    for variable_oh in brelaz min-domain min-domdeg min-domwdeg; do
	echo "${value_oh} ${variable_oh}";
        ./csp_least_squares_fitting -l <\
            heavy-tails/quasi-groups/heavy-tails-21-04-2005/${value_oh}/${variable_oh}/actual-size-cdf.txt;
        ./csp_least_squares_fitting -l <\
            heavy-tails/quasi-groups/heavy-tails-21-04-2005/${value_oh}/${variable_oh}/shorter-size-cdf.txt;
        ./csp_least_squares_fitting -l <\
            heavy-tails/quasi-groups/heavy-tails-21-04-2005/${value_oh}/${variable_oh}/lower-bound-size-cdf.txt;
    done;
    echo;
done;
