################################################################################
# sentinel
################################################################################

SENTINEL_VERSION = 1.0
SENTINEL_SITE = /home/max/forprc/sentinel_source
SENTINEL_SITE_METHOD = local

define SENTINEL_BUILD_CMDS
	$(MAKE) $(TARGET_CONFIGURE_OPTS) -C $(@D) all
endef

define SENTINEL_INSTALL_TARGET_CMDS
	$(INSTALL) -D -m 0755 $(@D)/sentinel $(TARGET_DIR)/usr/bin/sentinel
endef

$(eval $(generic-package))
