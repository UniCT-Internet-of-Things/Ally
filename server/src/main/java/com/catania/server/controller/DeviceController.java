package com.catania.server.controller;

import java.util.List;

import org.springframework.stereotype.Controller;
import org.springframework.ui.Model;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RequestParam;

import com.catania.server.repository.DeviceRepository;

@Controller
@RequestMapping("/")
public class DeviceController {

    private final DeviceRepository repository;

    public DeviceController(DeviceRepository repository) {
        this.repository = repository;
    }

    @GetMapping
    public String index() {
        return "redirect:/home";
    }

    @GetMapping("/home")
    public String home(@RequestParam(required = false) String mac, Model model) {

        if (mac != null && !mac.isEmpty()) {
            repository.findByMac(mac).ifPresentOrElse(
                    device -> model.addAttribute("dispositivi", List.of(device)),
                    () -> model.addAttribute("dispositivi", List.of()));

            model.addAttribute("searchQuery", mac);
        } else {
            model.addAttribute("dispositivi", repository.findAll());
        }

        return "home";
    }

    @GetMapping("/palantir")
    public String digitalTwin() {
        return "palantir_view"; // Questo cercherà il file palantir_view.html in templates
    }
}