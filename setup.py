#*===============================================================================================================================
#* LEGEND
#*-------------------------------------------------------------------------------------------------------------------------------
#! Missing
#& Missing unimportant
#~ Revision notes
#? Questions
#* Section
#^ Important
# Normal comment
#// Deprecated code
#*===============================================================================================================================

#* IMPORTS
# `Path` (`pathlib`)
from pathlib import Path
# `setup`, `find_packages` and `Extension` (`setuptools`)
from setuptools import setup,find_packages,Extension

#* SETUP
# Execute `setup` function
setup(
    name="pyrcore",
    version="0.0.1",
    author="Ricardo Werner Rivas",
    author_email="ricardowernerrivas@gmail.com",
    description="Creates an R core for Python",
    long_description=(Path(__file__).parent/"README.md").read_text("utf8"),
    long_description_content_type="text/markdown",
    licence="MIT",
    license_files=["LICENSE"],
    url="https://github.com/Ricardo-Werner-Rivas/pyrcore/tree/c_migration",
    project_urls={"Bug Tracker":"https://github.com/Ricardo-Werner-Rivas/pyrcore/issues","Repository":"https://github.com/Ricardo-Werner-Rivas/pyrcore"},
    packages=find_packages(),
    install_requires=["numpy"],
    extras_require={
        "pandas":["pandas"]
    },
    ext_modules=[Extension("pyrcore.core.vector",["pyrcore\\core\\vector.c"])]
)