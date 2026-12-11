Name:       owly-ask
Version:    0.1.0
Release:    1
Summary:    AirDrop request prompt for owly on Sailfish OS
License:    MIT
URL:        https://github.com/pessi-v/xperia-xz1-compact-lilac-sailfishos-v2
Source0:    %{name}-%{version}.tar.bz2
BuildRequires: pkgconfig(sailfishapp)
BuildRequires: pkgconfig(Qt5Core)
BuildRequires: pkgconfig(Qt5Qml)
BuildRequires: pkgconfig(Qt5Quick)
Requires:   sailfishsilica-qt5
Requires:   lipstick-jolla-home-qt5-components

%description
The system dialog `owly agent` shows for an incoming AirDrop
request: who sends what, with Decline and Accept. Exits 0 for
accept, 1 for decline, 2 for no answer.

%prep
%setup -q -n %{name}-%{version}

%build
%qmake5
make %{?_smp_mflags}

%install
%qmake5_install

%files
%{_bindir}/%{name}
%{_datadir}/%{name}
