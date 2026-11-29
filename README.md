# `pyrcore`
[Python]:https://img.shields.io/badge/python-3.15.2-&
[Supported CPython]:https://img.shields.io/badge/python->=3.10-&?label=CPython
[Version]:https://img.shields.io/pypi/v/pyrcore
[License]:https://img.shields.io/github/license/Ricardo-Werner-Rivas/pyrcore

|About|Information|
|---|---|
|Development Python version|[![Python]](https://www.python.org/downloads/release/python-3152/)|
|Supported Python distributions|[![Supported CPython]](https://www.python.org/downloads)|
|Packaging|[![Version]](https://pypi.org/project/pyrcore/) [![License]](https://github.com/Ricardo-Werner-Rivas/pyrcore/blob/PyPI/LICENSE)|
## About the Project
`pyrcore` is a Python package that provides a set of R native objects to simplify coding tasks related to time series analysis in Python.
This simplification easier Python/R learning, a smoother transition between the two languages' usages and improved time-bound data management, as periodic time periods are now managed by the recreation of R `ts` objects using integer atomic vectors instead of `datetime` objects.
## Table of Contents
* [Installation](#installation)
* [Current Features](#current-features)
* [Dependency Policy](#dependency-policy)
* [Contribution](#contribution)
* [Building](#building)
## Installation
You can install the `pyrcore` package from **PyPI** like so:
```powershell
pip install pyrcore
```
## Current Features
|Feature|PyPI|TestPyPI|Status|
|-------|----|--------|------|
|R atomic vectors|✅|✅|**Stable**|
|Combination function `c()`|✅|✅|**Stable**|
|R matrixes and `matrix()` function|✅|✅|**Stable**|
|R `ts` class|✅|✅|<ins>Debugging</ins>|
|R `mts` class|❌|❌|<ins>Development</ins>|
|`ts()` function|❌|❌||
## Dependency Policy
This project aims to be as package independent as possible.

At the moment, this project depends on `numpy` for core functionalities and `pandas` for optional ones.

This project will **NOT** depend on `pandas` for <ins>**core functionalities**</ins>.
## Contribution
This project is part of my <ins>Final Degree Project</ins> (in spanish: *Trabajo de Fin de Grado* or *TFG*), so I won't be accepting contributions to this repository until the project is finished and defended.
However, no rule forbids me to learn from other people, so I'll be reading pull requests from forked repositories, but I will code any changes myself. I will not incorporate any changes that I don't understand.

Once the project is defended, contributions will be open. To contribute, fork this repository and clone it locally.

There are two branches:
* **PyPI**: the main branch, for releases.
* **TestPyPI**: for pre-releases or development versions.

Pull requests from TestPyPI to PyPI will only be done by the owner when a new release is ready.
### Building
To build the project you only have to fork this repository and clone your fork.

Each code file starts with a comment legend. For this to be useful, you will need to install the [Colorful Comments Refreshed](https://marketplace.visualstudio.com/items?itemName=AllemandInstable.colorful-comments-refreshed) extension for **VSCode** and change the last tag from `todo` to `¡`.
<details>
<summary>The final configuration of the extension (in user's <code>settings.json</code>) is the following:</summary>

```json
{
    "colorful-comments-refreshed.tags": [
        {
            "tag": "!",
            "color": "#FF2D00",
            "strikethrough": false,
            "backgroundColor": "transparent"
        },
        {
            "tag": "?",
            "color": "#0076FF",
            "strikethrough": false,
            "backgroundColor": "transparent"
        },
        {
            "tag": "//",
            "color": "#474747",
            "strikethrough": true,
            "backgroundColor": "transparent"
        },
        {
            "tag": "^",
            "color": "#EAF622",
            "strikethrough": false,
            "backgroundColor": "transparent"
        },
        {
            "tag": "*",
            "color": "#28FF00",
            "strikethrough": false,
            "backgroundColor": "transparent"
        },
        {
            "tag": "&",
            "color": "#FF06A0",
            "strikethrough": false,
            "backgroundColor": "transparent"
        },
        {
            "tag": "~",
            "color": "#BE00FF",
            "strikethrough": false,
            "backgroundColor": "transparent"
        },
        {
            "tag": "¡",
            "color": "#FF8C00",
            "strikethrough": false,
            "backgroundColor": "transparent"
        }
    ]
}
```
</details>

### Branch merging
To merge branches properly with PyPI branch in your cloned repository, you will need to have the `.gitattributes` file in the PyPI branch and execute the following commands, while in repo directory, in your **PowerShell**:
```powershell
git config merge.keepPyPIFiles.name "Keep README.md and setup.cfg from PyPI branch on merge"
git config merge.keepPyPIFiles.driver "bash -c 'cp $(git rev-parse --show-toplevel)/$3 $2'"
```
This way, `README.md` and `setup.cfg` files will not be overwritten in the PyPI branch.