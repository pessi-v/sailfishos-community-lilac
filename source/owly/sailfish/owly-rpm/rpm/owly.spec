Name:       owly
Version:    0.1.0
Release:    1
Summary:    AirDrop over AWDL for the Xperia XZ1 Compact (lilac)
License:    MIT
URL:        https://github.com/pessi-v/xperia-xz1-compact-lilac-sailfishos-v2
# Prebuilt: owlyd and owly are cross-built from owly (github.com/t4t5/owly) with the lilac backend
# patch (owly/build.sh); payload/ holds them and the Sailfish OS integration files.
Requires:   owly-ask
Requires:   polkit
Requires:   jolla-settings
Requires:   nemo-qml-plugin-dbus-qt5

%description
owlyd, the radio service that turns the Wi-Fi chip into an AWDL cell
(lilac backend, kernel with the AWDL patches), and owly, whose agent
does AirDrop for the session: the top menu's AirDrop switch receives
for 10 minutes and asks with owly-ask; owly-airdrop-share sends from
the share menu.

%prep

%build

%install
P=%{_builddir}/../payload
[ -d "$P" ] || P=$PWD/payload
install -D -m755 $P/owlyd %{buildroot}%{_libexecdir}/owly/owlyd
install -D -m644 $P/LICENSE %{buildroot}%{_datadir}/licenses/%{name}/LICENSE
install -D -m755 $P/owly %{buildroot}%{_bindir}/owly
install -D -m644 $P/owlyd.service %{buildroot}%{_unitdir}/owlyd.service
install -D -m644 $P/io.github.t4t5.Owly.service %{buildroot}%{_datadir}/dbus-1/system-services/io.github.t4t5.Owly.service
install -D -m644 $P/io.github.t4t5.Owly.conf %{buildroot}%{_sysconfdir}/dbus-1/system.d/io.github.t4t5.Owly.conf
install -D -m644 $P/io.github.t4t5.Owly.policy %{buildroot}%{_datadir}/polkit-1/actions/io.github.t4t5.Owly.policy
install -D -m644 $P/50-owly.rules %{buildroot}%{_datadir}/polkit-1/rules.d/50-owly.rules
install -D -m644 $P/owly-agent.service %{buildroot}%{_userunitdir}/owly-agent.service
install -D -m644 $P/io.github.t4t5.Owly.Agent.service %{buildroot}%{_datadir}/dbus-1/services/io.github.t4t5.Owly.Agent.service
install -D -m644 $P/airdrop.json %{buildroot}%{_datadir}/jolla-settings/entries/airdrop.json
install -D -m644 $P/EnableSwitch.qml %{buildroot}%{_datadir}/jolla-settings/pages/airdrop/EnableSwitch.qml

%post
systemctl daemon-reload || :

%postun
systemctl daemon-reload || :

%files
%{_datadir}/licenses/%{name}/LICENSE
%{_libexecdir}/owly/owlyd
%{_bindir}/owly
%{_unitdir}/owlyd.service
%{_datadir}/dbus-1/system-services/io.github.t4t5.Owly.service
%config %{_sysconfdir}/dbus-1/system.d/io.github.t4t5.Owly.conf
%{_datadir}/polkit-1/actions/io.github.t4t5.Owly.policy
%{_datadir}/polkit-1/rules.d/50-owly.rules
%{_userunitdir}/owly-agent.service
%{_datadir}/dbus-1/services/io.github.t4t5.Owly.Agent.service
%{_datadir}/jolla-settings/entries/airdrop.json
%{_datadir}/jolla-settings/pages/airdrop/EnableSwitch.qml
