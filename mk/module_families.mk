ifndef LIBFT_MODULE_FAMILIES_INCLUDED
LIBFT_MODULE_FAMILIES_INCLUDED := 1
# Stable module IDs and their source families. Archive output paths stay flat.
LIBFT_FAMILY_Core := Basic Errno Advanced CPP_class Template
LIBFT_FAMILY_Memory := CMA SCMA Buffer
LIBFT_FAMILY_System := Compatebility System_utils Time
LIBFT_FAMILY_Concurrency := PThread Threading CrossProcess
LIBFT_FAMILY_Numerics := Math Geometry RNG
LIBFT_FAMILY_IO := File Filesystem GetNextLine Printf ReadLine
LIBFT_FAMILY_Text := Parser Regex Encoding
LIBFT_FAMILY_Formats := BMP CSV HTML JSon XML YAML
LIBFT_FAMILY_Data := Compression Storage Config
LIBFT_FAMILY_Network := Networking API URI
LIBFT_FAMILY_Security := Crypto Encryption
LIBFT_FAMILY_Diagnostics := Debug Logger Sink Observability Analytics
LIBFT_FAMILY_Services := Application CLI Command Scripting
LIBFT_FAMILY_Backends := DUMB GPGR
LIBFT_DOMAIN_ROOTS := AI Engine Development Physics Graphics Audio UI Game CardGame Voxel Input Multiplayer

LIBFT_FAMILIES := Core Memory System Concurrency Numerics IO Text Formats Data Network Security Diagnostics Services Backends
LIBFT_GROUPED_MODULES := $(foreach family,$(LIBFT_FAMILIES),$(LIBFT_FAMILY_$(family)))
LIBFT_MAPPED_MODULES := $(LIBFT_GROUPED_MODULES) $(LIBFT_DOMAIN_ROOTS)
ifneq ($(words $(LIBFT_MAPPED_MODULES)),$(words $(sort $(LIBFT_MAPPED_MODULES))))
$(error Duplicate module in mk/module_families.mk)
endif

$(foreach family,$(LIBFT_FAMILIES),$(foreach leaf,$(LIBFT_FAMILY_$(family)),$(eval LIBFT_PATH_$(leaf) := $(family)/$(leaf))))
$(foreach leaf,$(LIBFT_DOMAIN_ROOTS),$(eval LIBFT_PATH_$(leaf) := $(leaf)))
libft_module_dir = $(LIBFT_GLOBAL_GRAPH_PREFIX)Modules/$(LIBFT_PATH_$(1))
endif
