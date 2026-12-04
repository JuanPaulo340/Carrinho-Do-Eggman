DOXY_EXEC_PATH = C:/Users/unisanta/Downloads/PH/Projeto_escopo/CarrinhoEggman
DOXYFILE = C:/Users/unisanta/Downloads/PH/Projeto_escopo/CarrinhoEggman/-
DOXYDOCS_PM = C:/Users/unisanta/Downloads/PH/Projeto_escopo/CarrinhoEggman/perlmod/DoxyDocs.pm
DOXYSTRUCTURE_PM = C:/Users/unisanta/Downloads/PH/Projeto_escopo/CarrinhoEggman/perlmod/DoxyStructure.pm
DOXYRULES = C:/Users/unisanta/Downloads/PH/Projeto_escopo/CarrinhoEggman/perlmod/doxyrules.make

.PHONY: clean-perlmod
clean-perlmod::
	rm -f $(DOXYSTRUCTURE_PM) \
	$(DOXYDOCS_PM)

$(DOXYRULES) \
$(DOXYMAKEFILE) \
$(DOXYSTRUCTURE_PM) \
$(DOXYDOCS_PM): \
	$(DOXYFILE)
	cd $(DOXY_EXEC_PATH) ; doxygen "$<"
