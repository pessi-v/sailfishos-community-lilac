Name:       owly-airdrop-share
Version:    0.1.0
Release:    1
Summary:    AirDrop in the Sailfish OS share menu, through owly
License:    MIT
URL:        https://github.com/pessi-v/xperia-xz1-compact-lilac-sailfishos-v2
Source0:    %{name}-%{version}.tar.bz2
BuildRequires: pkgconfig(Qt5Core)
BuildRequires: pkgconfig(Qt5DBus)
BuildRequires: pkgconfig(nemotransferengine-qt5)
Requires:   nemo-transferengine-qt5
Requires:   declarative-transferengine-qt5

%description
A share menu method "AirDrop": its page lists AirDrop receivers that
`owly agent` finds nearby, and the transfer plugin sends the shared file
through the agent, with progress in the Transfers page.

%prep
%setup -q -n %{name}-%{version}

%build
%qmake5
make %{?_smp_mflags}

%install
%qmake5_install

%files
%{_libdir}/nemo-transferengine/plugins/sharing/libowlyairdropshareplugin.so
%{_libdir}/nemo-transferengine/plugins/transfer/libowlyairdroptransferplugin.so
%{_datadir}/nemo-transferengine/plugins/sharing/AirDropShare.qml
