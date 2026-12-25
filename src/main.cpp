
name: Build Custom Menu Music

on:
  push:
    branches:
      - "**"
  workflow_dispatch:

jobs:
  build:
    name: Build ${{ matrix.target }}
    strategy:
      fail-fast: false
      matrix:
        include:
          - os: windows-latest
            target: Win64
          - os: macos-latest
            target: MacOS

    runs-on: ${{ matrix.os }}

    steps:
      - name: Checkout
        uses: actions/checkout@v7

      - name: Build
        uses: geode-sdk/build-geode-mod@main
        with:
          sdk: "given"
          target: ${{ matrix.target }}
          combine: true

  package:
    runs-on: ubuntu-latest
    needs: build

    steps:
      - name: Combine Builds
        uses: geode-sdk/build-geode-mod/combine@main
        id: combine

      - name: Upload Artifact
        uses: actions/upload-artifact@v7
        with:
          name: Custom-Menu-Music-PC
          path: ${{ steps.combine.outputs.build-output }}
