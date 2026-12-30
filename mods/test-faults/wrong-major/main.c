/* 006 T036: built against a host interface 2.0 (no gtasamf header: only its own
 * version section). */
__asm__(".section .custom_section.gtasamf.api,\"\",@\n.ascii \"2.0\"\n.text\n");
__attribute__((export_name("gtasamf_on_loaded"))) void
gtasamf_on_loaded(int api_minor) {
  (void)api_minor;
}
