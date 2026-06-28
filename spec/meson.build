# Collect inputs for main.lcf
main_lsf = files('main.lsf')
main_lcf_template = subproject('NitroSDK').get_variable('main_lcf_template')

# Generate main.lcf
main_lcf = custom_target('main.lcf',
    output: 'main.lcf',
    input: main_lsf + main_lcf_template,
    command: [makelcf_exe, '@INPUT@','@OUTPUT@']
)

filesys_csv = files('filesys.csv')
icon_png = files('icon.png')

rom_header_template = files('rom_header_template.sbin')
rom_ini = files('rom.ini')
