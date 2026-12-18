# Use a private cache per checkout. A missing campus mount must not fill HOME.
.PHONY: campus campus-analytics campus-tests campus-plan campus-clean clean-logs
campus campus-analytics campus-tests campus-plan:
	@sh $(LIBFT_GLOBAL_GRAPH_PREFIX)mk/campus.sh "$@" "$(MAKE)"

campus-clean:
	@sh $(LIBFT_GLOBAL_GRAPH_PREFIX)mk/campus.sh "$@"

clean-logs:
	@rm -rf tmp/build_logs $(LIBFT_GLOBAL_GRAPH_PREFIX)Test/tmp/build_logs $(LIBFT_GLOBAL_GRAPH_PREFIX)tmp/build_logs
